#!/usr/bin/env python3
"""评分流程的端到端回归；只修改临时副本，永不改学员文件。"""
import contextlib
import importlib.util
import io
import json
from pathlib import Path
import shutil
import tempfile
from types import SimpleNamespace
import unittest

SOURCE = Path(__file__).resolve().parents[1]
spec = importlib.util.spec_from_file_location('daily_lab', SOURCE / 'tools/lab.py')
lab = importlib.util.module_from_spec(spec)
spec.loader.exec_module(lab)


class RunnerTest(unittest.TestCase):
    def setUp(self):
        self.temporary = tempfile.TemporaryDirectory(prefix='daily-lab-check-')
        lab.ROOT = Path(self.temporary.name)
        for folder in ('include', 'tests', 'tools', 'examples', 'labs', 'prompts', 'docs'):
            shutil.copytree(SOURCE / folder, lab.ROOT / folder, ignore=shutil.ignore_patterns('__pycache__'))
        for name in ('.clang-format', 'labs.json'):
            shutil.copy2(SOURCE / name, lab.ROOT / name)
        (lab.ROOT / 'reports').mkdir()
        self.args = SimpleNamespace(quick=True, seed=42, iterations=100, timeout=3)

    def tearDown(self):
        lab.ROOT = SOURCE
        self.temporary.cleanup()

    def grade(self, day, **kwargs):
        with contextlib.redirect_stdout(io.StringIO()):
            passed = lab.grade(lab.resolve(day), self.args, **kwargs)
        report = json.loads((lab.ROOT / 'reports' / ('d' + day + '-latest-grade.json')).read_text())
        return passed, report

    def test_example_and_compile_error(self):
        passed, report = self.grade('00')
        self.assertTrue(passed)
        self.assertEqual(report['provisional_score'], 100)
        self.assertFalse(report['automatic_pass'])
        (lab.ROOT / 'examples/d00/solution.hpp').write_text('invalid c++\n')
        passed, report = self.grade('00')
        self.assertFalse(passed)
        self.assertEqual(report['behavior_score'], 0)
        self.assertEqual(report['modes']['release']['status'], 'compile_failed')

    def test_incomplete_solution_never_earns_behavior_points(self):
        passed, report = self.grade('01')
        self.assertFalse(passed)
        self.assertEqual(report['behavior_score'], 0)
        self.assertEqual(report['provisional_score'], 10)
        self.assertIn('TODO', report['modes']['release']['cases']['basic']['output'])

    def test_broken_counter_and_stale_prompt(self):
        path = lab.ROOT / 'examples/d00/solution.hpp'
        path.write_text(path.read_text().replace('value_.fetch_add(delta)', 'value_.fetch_add(delta + 1)'))
        passed, report = self.grade('00')
        self.assertFalse(passed)
        self.assertEqual(report['behavior_score'], 0)
        path.write_text(path.read_text() + '\n// changed after grading\n')
        with contextlib.redirect_stdout(io.StringIO()):
            lab.prompt(lab.resolve('00'), 'review')
        text = (lab.ROOT / 'reports/d00-review-prompt.md').read_text()
        self.assertIn('不一致，必须重跑', text)

    def test_missing_sanitizer_is_not_a_pass(self):
        self.args.quick = False
        unavailable = {mode: {'available': False} for mode in ('asan', 'tsan')}
        passed, report = self.grade('00', availability=unavailable)
        self.assertFalse(passed)
        self.assertEqual(report['provisional_score'], 100)
        self.assertIsNone(report['verified_score'])
        self.assertFalse(report['automatic_pass'])

    def test_timeout_is_failure(self):
        path = lab.ROOT / 'examples/d00/solution.hpp'
        path.write_text(path.read_text().replace('return value_.fetch_add(delta);', 'for (;;) { value_.fetch_add(delta); }'))
        self.args.timeout = 1
        passed, report = self.grade('00')
        self.assertFalse(passed)
        self.assertTrue(report['modes']['release']['cases']['basic']['timeout'])
        self.assertEqual(report['behavior_score'], 0)

    def test_benchmark_pipeline_with_temporary_baseline(self):
        item = lab.resolve('10')
        (lab.ROOT / item['path'] / 'solution.hpp').write_text('#pragma once\n#include "oracles.hpp"\n')
        args = SimpleNamespace(seed=42, iterations=500, timeout=10, repeats=2)
        with contextlib.redirect_stdout(io.StringIO()):
            self.assertTrue(lab.bench(item, args))
        report = json.loads((lab.ROOT / 'reports/d10-latest-benchmark.json').read_text())
        self.assertEqual(len(report['rows']), 4)
        self.assertEqual(len(report['summary']), 2)
        self.assertTrue(all(row['operations'] == 1000 for row in report['rows']))


if __name__ == '__main__':
    unittest.main(verbosity=2)
