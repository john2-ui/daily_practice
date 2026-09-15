PYTHON ?= python3
DAY ?= 01
SEED ?= 20260915
.PHONY: help list doctor test grade all hint prompt format bench selftest check-runner
help:
	@$(PYTHON) tools/lab.py --help
list doctor selftest:
	@$(PYTHON) tools/lab.py $@
check-runner:
	@$(PYTHON) tools/test_runner.py
test:
	@$(PYTHON) tools/lab.py grade $(DAY) --quick --seed $(SEED)
grade:
	@$(PYTHON) tools/lab.py grade $(DAY) --seed $(SEED)
all:
	@$(PYTHON) tools/lab.py grade all --quick --seed $(SEED)
hint:
	@$(PYTHON) tools/lab.py hint $(DAY) --level $(or $(LEVEL),1)
prompt:
	@$(PYTHON) tools/lab.py prompt $(DAY) --kind $(or $(KIND),review)
format:
	@$(PYTHON) tools/lab.py format $(DAY)
bench:
	@$(PYTHON) tools/lab.py bench $(DAY)
