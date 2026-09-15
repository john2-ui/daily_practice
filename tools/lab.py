#!/usr/bin/env python3
"""Daily C++ Lab runner. Python 3.8+, standard library only, Linux/POSIX."""
import argparse
import datetime as dt
import hashlib
import json
import os
from pathlib import Path
import platform
import resource
import shlex
import shutil
import signal
import statistics
import subprocess
import sys
import tempfile
import time

ROOT = Path(__file__).resolve().parents[1]
LABS = json.loads((ROOT / 'labs.json').read_text(encoding='utf-8'))
CASES = {'basic': 20, 'edge': 20, 'model': 25, 'stress': 25}
MODES = {
    'release': ['-O2'],
    'asan': ['-O1', '-g', '-fno-omit-frame-pointer', '-fsanitize=address,undefined'],
    'tsan': ['-O1', '-g', '-fno-omit-frame-pointer', '-fsanitize=thread'],
}
INCLUDES = [ROOT / 'include', ROOT / 'tests/support', ROOT / 'tests/suites']


def resolve(day):
    value = str(day).lower().removeprefix('d') if sys.version_info >= (3, 9) else str(day).lower().lstrip('d')
    if not value.isdigit():
        raise ValueError('Lab 编号应为 00..24，或 grade all')
    value = value.zfill(2)
    if value == '00':
        return {'id': '00', 'title': '评分器示例', 'path': 'examples/d00', 'suite': 'demo', 'hints': ['修改 Counter 验证评分变化。'] * 3}
    for lab in LABS:
        if lab['id'] == value:
            return lab
    raise ValueError('未知 Lab: ' + value)


def compiler():
    # CXX accepts a compiler executable or shell-like argv; never evaluated by a shell.
    command = shlex.split(os.environ.get('CXX', 'clang++' if shutil.which('clang++') else 'g++'))
    if not command or not shutil.which(command[0]):
        raise RuntimeError('找不到 C++ 编译器；安装 g++ 或设置 CXX=/path/to/clang++')
    return command


def limits():
    resource.setrlimit(resource.RLIMIT_CORE, (0, 0))
    resource.setrlimit(resource.RLIMIT_FSIZE, (64 * 1024 * 1024, 64 * 1024 * 1024))


def run(command, timeout=30, env=None):
    """Bound runtime, output file size, and the entire child process group."""
    started = time.monotonic()
    environment = os.environ.copy()
    environment.update(env or {})
    with tempfile.TemporaryFile() as output:
        try:
            process = subprocess.Popen(
                [str(part) for part in command], cwd=str(ROOT), stdout=output,
                stderr=subprocess.STDOUT, env=environment,
                start_new_session=True, preexec_fn=limits,
            )
        except OSError as error:
            return {'command': list(map(str, command)), 'returncode': None, 'timeout': False,
                    'seconds': 0, 'output': str(error), 'ok': False}
        timed_out = False
        try:
            process.wait(timeout=timeout)
        except subprocess.TimeoutExpired:
            timed_out = True
            os.killpg(process.pid, signal.SIGKILL)
            process.wait()
        finally:
            # Reap spawned descendants even if their parent exits early.
            try:
                os.killpg(process.pid, signal.SIGKILL)
            except ProcessLookupError:
                pass
        output.seek(0, os.SEEK_END)
        length = output.tell()
        output.seek(max(0, length - 16000))
        text = output.read().decode('utf-8', errors='replace')
        if length > 16000:
            text = '[earlier output truncated]\n' + text
    return {'command': list(map(str, command)), 'returncode': process.returncode,
            'timeout': timed_out, 'seconds': round(time.monotonic() - started, 4),
            'output': text, 'ok': process.returncode == 0 and not timed_out}


def sanitizer_env(mode):
    if mode == 'asan':
        return {'ASAN_OPTIONS': 'detect_leaks=1:halt_on_error=1:exitcode=86',
                'UBSAN_OPTIONS': 'halt_on_error=1:print_stacktrace=1:exitcode=87'}
    if mode == 'tsan':
        return {'TSAN_OPTIONS': 'halt_on_error=1:exitcode=88'}
    return {}


def build(lab, mode='release', oracle=False, main=None):
    folder = ROOT / 'build' / ('oracle' if oracle else 'student') / ('d' + lab['id']) / mode
    folder.mkdir(parents=True, exist_ok=True)
    binary = folder / ('bench' if main else 'test')
    if binary.exists():
        binary.unlink()
    command = compiler() + ['-std=c++17', '-pthread', '-Wall', '-Wextra', '-Wpedantic', '-Werror']
    command += MODES[mode] + ['-DLAB_ID=' + str(int(lab['id']))]
    for directory in INCLUDES + [ROOT / lab['path']]:
        command += ['-I', str(directory)]
    if oracle:
        command += ['-DLAB_ORACLE=1']
    command += [str(main or ROOT / lab['path'] / 'main.cpp'), '-o', str(binary)]
    result = run(command, 90)
    return binary, result


def probes():
    """Only known-correct standalone probes can classify a sanitizer unavailable."""
    folder = ROOT / 'build/probes'
    folder.mkdir(parents=True, exist_ok=True)
    source = folder / 'probe.cpp'
    source.write_text('#include <atomic>\n#include <thread>\nint main(){std::atomic<int> n{0};std::thread t([&]{++n;});t.join();return n==1?0:1;}\n')
    results = {}
    for mode in ('asan', 'tsan'):
        binary = folder / mode
        command = compiler() + ['-std=c++17', '-pthread'] + MODES[mode] + [str(source), '-o', str(binary)]
        built = run(command, 60)
        runs = [run([binary], 10, sanitizer_env(mode)) for _ in range(3)] if built['ok'] else []
        results[mode] = {'available': built['ok'] and all(r['ok'] for r in runs), 'build': built, 'runs': runs}
    return results


def source_hash(lab):
    paths = list((ROOT / lab['path']).glob('*.hpp')) + list((ROOT / lab['path']).glob('*.cpp'))
    # Include all implementation headers because D18 may reuse D17, plus the harness.
    paths += list((ROOT / 'labs').rglob('*.hpp'))
    paths += list((ROOT / 'include').rglob('*.hpp')) + list((ROOT / 'tests').rglob('*.hpp')) + list((ROOT / 'tests').rglob('*.cpp'))
    paths += [ROOT / 'labs.json', ROOT / 'tools/lab.py', ROOT / '.clang-format']
    digest = hashlib.sha256()
    for path in sorted(set(paths)):
        digest.update(str(path.relative_to(ROOT)).encode())
        digest.update(path.read_bytes())
    return digest.hexdigest()


def format_check(lab, fix=False):
    formatter = os.environ.get('CLANG_FORMAT', 'clang-format')
    if not shutil.which(formatter):
        return {'ok': False, 'available': False, 'output': '未安装 clang-format；格式检查未验证'}
    results = []
    paths = sorted((ROOT / lab['path']).glob('*.hpp')) + sorted((ROOT / lab['path']).glob('*.cpp'))
    for path in paths:
        if fix:
            results.append(run([formatter, '-i', path]))
        else:
            result = run([formatter, path])
            # Formatted files can exceed diagnostic tail limits; use a bounded independent read.
            if result['ok']:
                formatted = subprocess.check_output([formatter, str(path)], timeout=30)
                result['ok'] = formatted == path.read_bytes()
                result['output'] = '' if result['ok'] else '需要格式化: ' + str(path.relative_to(ROOT))
            results.append(result)
    return {'ok': all(r['ok'] for r in results), 'available': True, 'files': results}


def save_report(report, suffix='grade'):
    folder = ROOT / 'reports'
    folder.mkdir(exist_ok=True)
    stamp = dt.datetime.now(dt.timezone.utc).strftime('%Y%m%dT%H%M%S.%fZ')
    path = folder / ('d' + report['day'] + '-' + stamp + '-' + suffix + '.json')
    report['report_path'] = str(path.relative_to(ROOT))
    data = json.dumps(report, ensure_ascii=False, indent=2) + '\n'
    path.write_text(data, encoding='utf-8')
    (folder / ('d' + report['day'] + '-latest-' + suffix + '.json')).write_text(data, encoding='utf-8')
    return path


def grade(lab, args, availability=None):
    modes = ['release'] if args.quick else ['release', 'asan', 'tsan']
    availability = availability if availability is not None else ({} if args.quick else probes())
    report = {'day': lab['id'], 'title': lab['title'], 'utc': dt.datetime.now(dt.timezone.utc).isoformat(),
              'seed': args.seed, 'iterations': args.iterations, 'timeout_per_case_s': args.timeout,
              'source_sha256': source_hash(lab), 'compiler': run(compiler() + ['--version'])['output'].splitlines()[0],
              'platform': platform.platform(), 'quick': args.quick, 'modes': {},
              'sanitizer_probes': availability, 'manual_review': 'pending: algorithm, proof, naming, complexity'}
    print('\nD{} {}'.format(lab['id'], lab['title']), flush=True)
    for mode in modes:
        if mode != 'release' and not availability[mode]['available']:
            report['modes'][mode] = {'status': 'unavailable', 'cases': {}}
            print('  {}: UNAVAILABLE（环境探针失败，未验证）'.format(mode), flush=True)
            continue
        binary, compiled = build(lab, mode)
        record = {'status': 'compiled' if compiled['ok'] else 'compile_failed', 'build': compiled, 'cases': {}}
        report['modes'][mode] = record
        if not compiled['ok']:
            print('  {}: COMPILE FAIL\n{}'.format(mode, compiled['output'][-2500:]), flush=True)
            continue
        for name in CASES:
            result = run([binary, name, str(args.seed), str(args.iterations)], args.timeout, sanitizer_env(mode))
            result['ok'] = result['ok'] and 'LAB_PASS ' + name in result['output'].splitlines()
            record['cases'][name] = result
            status = 'PASS' if result['ok'] else ('TIMEOUT' if result['timeout'] else 'FAIL')
            print('  {}/{}: {}'.format(mode, name, status), flush=True)
            if not result['ok']:
                print('    ' + result['output'][-1000:].strip().replace('\n', '\n    '), flush=True)
    report['format'] = format_check(lab)
    release = report['modes']['release']['cases']
    report['behavior_score'] = sum(points for name, points in CASES.items() if release.get(name, {}).get('ok'))
    report['format_score'] = 10 if report['format']['ok'] else 0
    report['provisional_score'] = report['behavior_score'] + report['format_score']
    complete = not args.quick and all(report['modes'][mode]['status'] != 'unavailable' for mode in modes)
    safe = all(report['modes'][mode].get('cases', {}).get(name, {}).get('ok', False) for mode in modes for name in CASES)
    # A clean machine score still needs the independent design/progress/algorithm check-off.
    report['verified_score'] = report['provisional_score'] if complete and safe else (0 if complete else None)
    report['automatic_pass'] = bool(complete and safe and report['format']['ok'])
    report['learning_pass'] = False  # A human check-off cannot be inferred from test output.
    path = save_report(report)
    print('  快速行为+格式: {}/100；完整自动验收: {}；人工验收待完成'.format(
        report['provisional_score'], 'PASS' if report['automatic_pass'] else ('FAIL' if complete else '未完成')), flush=True)
    print('  报告: ' + str(path.relative_to(ROOT)), flush=True)
    return (report['provisional_score'] == 100) if args.quick else report['automatic_pass']


def selftest(args):
    """Prove positive baselines, incomplete stubs, timeout and sanitizer failure paths."""
    ok = True
    results = []
    available = probes() if args.sanitizers else {}
    for lab in [resolve('00')] + LABS:
        oracle = lab['id'] != '00'
        binary, built = build(lab, oracle=oracle)
        cases = {}
        if built['ok']:
            for name in CASES:
                result = run([binary, name, '42', str(args.iterations)], args.timeout)
                result['ok'] = result['ok'] and 'LAB_PASS ' + name in result['output'].splitlines()
                cases[name] = result
        passed = built['ok'] and len(cases) == 4 and all(r['ok'] for r in cases.values())
        for mode, info in available.items():
            if not info['available']:
                continue
            binary_san, compiled_san = build(lab, mode=mode, oracle=oracle)
            if not compiled_san['ok']:
                passed = False
                cases[mode + '/build'] = compiled_san
                continue
            for name in CASES:
                result = run([binary_san, name, '42', str(args.iterations)], args.timeout, sanitizer_env(mode))
                result['ok'] = result['ok'] and 'LAB_PASS ' + name in result['output'].splitlines()
                cases[mode + '/' + name] = result
                passed &= result['ok']
        ok &= passed
        results.append({'day': lab['id'], 'build': built, 'cases': cases, 'ok': passed})
        print('D{} behavior oracle: {}'.format(lab['id'], 'PASS' if passed else 'FAIL'), flush=True)
        if not passed:
            print(built['output'][-2500:] if not built['ok'] else str({k:v for k,v in cases.items() if not v['ok']}), flush=True)
    # An independent fixture, never the learner's current answer.
    folder = ROOT / 'build/selftest'
    folder.mkdir(parents=True, exist_ok=True)
    probes_result = {}
    fixture = folder / 'negative.cpp'
    fixture.write_text('#include <iostream>\nint main(){std::cerr << "deliberate assertion failure\\n"; return 1;}\n')
    binary = folder / 'negative'
    compiled = run(compiler() + [str(fixture), '-o', str(binary)], 60)
    negative = run([binary], 2) if compiled['ok'] else compiled
    negative_ok = compiled['ok'] and negative['returncode'] == 1
    probes_result['negative_exit'] = {'ok': negative_ok, 'result': negative}
    timed = run([sys.executable, '-c', 'import time; time.sleep(20)'], 0.15)
    probes_result['timeout'] = {'ok': timed['timeout'] and not timed['ok'], 'result': timed}
    for mode, info in available.items():
        if not info['available']:
            probes_result[mode] = {'ok': None, 'status': 'unavailable', 'probe': info}
            print(mode + ': UNAVAILABLE（Sanitizer 故障注入未验证）', flush=True)
            continue
        if mode == 'asan':
            code = 'int main(){int* p=new int[2]; delete[] p; volatile int index=0; return p[index];}\n'
        else:
            code = '#include <thread>\nint n=0;int main(){std::thread a([]{for(int i=0;i<10000;++i) ++n;});std::thread b([]{for(int i=0;i<10000;++i) ++n;});a.join();b.join();return 0;}\n'
        fixture.write_text(code)
        compiled = run(compiler()+['-std=c++17','-pthread']+MODES[mode]+[str(fixture),'-o',str(binary)],60)
        outcome = run([binary],10,sanitizer_env(mode)) if compiled['ok'] else compiled
        detected = compiled['ok'] and not outcome['ok'] and ('AddressSanitizer' if mode=='asan' else 'ThreadSanitizer') in outcome['output']
        probes_result[mode] = {'ok': detected, 'result': outcome}
        ok &= detected
        print(mode + ' fault injection: ' + ('PASS' if detected else 'FAIL'), flush=True)
    ok &= negative_ok and probes_result['timeout']['ok']
    report = {'day':'00','ok':bool(ok),'oracles':results,'runner_checks':probes_result}
    path = save_report(report, 'selftest')
    print('Selftest: {} — {}'.format('PASS' if ok else 'FAIL', path), flush=True)
    return bool(ok)


def prompt(lab, kind):
    template = (ROOT / 'prompts' / (kind + '.md')).read_text(encoding='utf-8')
    parts = [template, '\n# 本次 Lab\n', (ROOT / lab['path'] / 'README.md').read_text(encoding='utf-8')]
    for name in ('solution.hpp', 'notes.md'):
        path = ROOT / lab['path'] / name
        parts += ['\n# ' + str(path.relative_to(ROOT)) + '\n', path.read_text(encoding='utf-8')]
    suite = ROOT / 'tests/suites' / (lab['suite'] + '.hpp')
    parts += ['\n# 当前公开测试\n', suite.read_text(encoding='utf-8')]
    latest = ROOT / 'reports' / ('d' + lab['id'] + '-latest-grade.json')
    if latest.exists():
        result = json.loads(latest.read_text(encoding='utf-8'))
        fresh = result.get('source_sha256') == source_hash(lab)
        parts += ['\n# 最近评分报告（与当前源码{}）\n'.format('一致' if fresh else '不一致，必须重跑'), latest.read_text(encoding='utf-8')]
    else:
        parts += ['\n没有评分报告，不能声称已运行测试。\n']
    path = ROOT / 'reports' / ('d' + lab['id'] + '-' + kind + '-prompt.md')
    path.parent.mkdir(exist_ok=True)
    path.write_text('\n'.join(parts), encoding='utf-8')
    print('已生成本地提示词包（未发送到任何服务）: ' + str(path))


def journal(lab):
    today = dt.datetime.now().strftime('%Y-%m-%d')
    path = ROOT / 'journal' / (today + '-d' + lab['id'] + '.md')
    if path.exists():
        print('记录已存在，保留内容: ' + str(path))
        return
    text = '# {} · D{} {}\n\n'.format(today, lab['id'], lab['title'])
    text += '## 用时与过程\n\n- 用时：\n- 最高提示级别：\n- 首次失败：\n- 修复原因：\n- 测试命令 / seed / 报告路径：\n- AI 是否参与设计、提示、审查或实现：\n\n'
    text += '## 口述验收（每项 0..4，共 20，人工填写）\n\n- 契约与所有权：\n- 不变量与线性化点：\n- 内存序与回收证明：\n- 反例、测试与局限：\n- 基线、优化证据与复盘：\n\n'
    text += '## 下一次闭卷重写\n\n建议 D+1 口述、D+7 重写、D+21 变更约束重做。\n'
    path.write_text(text, encoding='utf-8')
    print(path)


def bench(lab, args):
    supported = ('03','04','05','06','10','12','13','18')
    if lab['id'] not in supported:
        raise ValueError('可直接运行基准的 Lab: '+', '.join(supported)+'；其他题使用 docs/benchmark.md 实验模板')
    # Validate both sides before timing. Run release assertions, never sanitizer binaries for timing.
    timings = {}
    rows = []
    for oracle in (False, True):
        label = 'stdlib_baseline' if oracle else 'student'
        binary, compiled = build(lab, oracle=oracle)
        if not compiled['ok']:
            raise RuntimeError(compiled['output'])
        for case in CASES:
            result = run([binary,case,str(args.seed),'1000'],args.timeout)
            if not result['ok'] or 'LAB_PASS '+case not in result['output'].splitlines():
                raise RuntimeError(label+' 未通过正确性检查，停止基准\n'+result['output'])
        binary, compiled = build(lab, oracle=oracle, main=ROOT/'tests/benchmark.cpp')
        if not compiled['ok']:
            raise RuntimeError(compiled['output'])
        timings[label] = binary
    # Alternate A/B order to reduce monotonic thermal/frequency bias; discard warmups.
    for warmup in (True, False):
        repeats = 1 if warmup else args.repeats
        for repeat in range(repeats):
            order = list(timings) if repeat%2==0 else list(reversed(timings))
            for label in order:
                result = run([timings[label],str(args.iterations)],args.timeout)
                if not result['ok']:
                    raise RuntimeError(result['output'])
                record = json.loads(result['output'])
                if not warmup:
                    rows.append(dict(record, implementation=label, repeat=repeat))
    summary = {}
    for label in timings:
        values = [r['elapsed_ns'] for r in rows if r['implementation']==label]
        summary[label] = {'median_ns': statistics.median(values), 'min_ns': min(values), 'max_ns': max(values)}
    report = {'day':lab['id'],'platform':platform.platform(),'cpu_count':os.cpu_count(),
              'compiler':run(compiler()+['--version'])['output'].splitlines()[0], 'source_sha256':source_hash(lab),
              'iterations_per_worker':args.iterations,'warmup_runs':1,'repeats':args.repeats,
              'rows':rows,'summary':summary,'note':'这是批次总耗时与吞吐；不是逐操作 P99。线程创建不计入，结束协调与 join 计入。'}
    path = save_report(report,'benchmark')
    print(json.dumps(summary,ensure_ascii=False,indent=2))
    print('原始样本: '+str(path))
    return True


def positive(value):
    number = int(value)
    if number <= 0 or number > 1000000:
        raise argparse.ArgumentTypeError('范围应为 1..1000000')
    return number


def main():
    parser = argparse.ArgumentParser(description='每日并发手写 Lab：测试 / 打分 / 提示 / 复盘')
    commands = parser.add_subparsers(dest='command', required=True)
    commands.add_parser('list',help='列出核心课程')
    commands.add_parser('doctor',help='检查工具链与 Sanitizer 实际可用性')
    grade_parser = commands.add_parser('grade',help='完整打分；--quick 只跑 release 与格式')
    grade_parser.add_argument('day',nargs='?',default='01')
    grade_parser.add_argument('--quick',action='store_true')
    self_parser = commands.add_parser('selftest',help='测试行为基线与评分器；不修改学员文件')
    self_parser.add_argument('--sanitizers',action='store_true')
    for sub in (grade_parser,self_parser):
        sub.add_argument('--iterations',type=positive,default=2000)
        sub.add_argument('--timeout',type=positive,default=20)
        sub.add_argument('--seed',type=int,default=20260915)
    hint_parser = commands.add_parser('hint',help='仅显示指定层级提示')
    hint_parser.add_argument('day');hint_parser.add_argument('--level',type=int,choices=(1,2,3),default=1)
    prompt_parser = commands.add_parser('prompt',help='打包当前源码、题面、测试与报告')
    prompt_parser.add_argument('day');prompt_parser.add_argument('--kind',choices=('review','optimize','coach'),default='review')
    for name in ('format','journal'):
        sub=commands.add_parser(name);sub.add_argument('day')
    bp=commands.add_parser('bench',help='先验证再运行匹配工作负载基准')
    bp.add_argument('day');bp.add_argument('--iterations',type=positive,default=20000)
    bp.add_argument('--repeats',type=positive,default=5);bp.add_argument('--timeout',type=positive,default=30)
    bp.add_argument('--seed',type=int,default=20260915)
    args=parser.parse_args()
    if args.command=='list':
        for lab in LABS:
            print('D{}  {:<26} {} min  前置 {}'.format(lab['id'],lab['title'],lab['minutes'],','.join(lab['prerequisites']) or '-'))
        return 0
    if args.command=='doctor':
        print(run(compiler()+['--version'])['output'].splitlines()[0])
        print('Python '+platform.python_version())
        print('clang-format: '+str(shutil.which(os.environ.get('CLANG_FORMAT','clang-format'))))
        result=probes()
        for mode,info in result.items():
            print(mode+': '+('AVAILABLE' if info['available'] else 'UNAVAILABLE'))
            if not info['available']:
                print(info['build']['output'] if not info['build']['ok'] else '\n'.join(r['output'] for r in info['runs'] if not r['ok']))
        path=ROOT/'reports/doctor.json';path.write_text(json.dumps(result,indent=2)+'\n')
        return 0 if all(r['available'] for r in result.values()) else 2
    if args.command=='selftest':
        return 0 if selftest(args) else 1
    if args.command=='grade':
        selected=LABS if args.day=='all' else [resolve(args.day)]
        available={} if args.quick else probes()
        outcomes=[grade(lab,args,available) for lab in selected]
        return 0 if all(outcomes) else 1
    lab=resolve(args.day)
    if args.command=='hint':
        print('D{} Level {}: {}'.format(lab['id'],args.level,lab['hints'][args.level-1]))
    elif args.command=='prompt':
        prompt(lab,args.kind)
    elif args.command=='journal':
        journal(lab)
    elif args.command=='format':
        result=format_check(lab,fix=True)
        if not result['ok']:
            print(json.dumps(result,ensure_ascii=False));return 1
        print('已格式化 '+lab['path'])
    elif args.command=='bench':
        return 0 if bench(lab,args) else 1
    return 0


if __name__=='__main__':
    try:
        sys.exit(main())
    except (ValueError,RuntimeError,OSError,subprocess.SubprocessError) as error:
        print('ERROR: '+str(error),file=sys.stderr)
        sys.exit(2)
