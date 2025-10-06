.PHONY: run clean test install format lint

run:
	python3 example.py

test:
	python3 -m py_compile example.py
	@echo "Syntax check passed"

install:
	# No dependencies to install - uses standard library only
	@echo "No dependencies required"

format:
	@command -v black >/dev/null 2>&1 && black example.py || echo "black not found, skipping formatting"

lint:
	@command -v pylint >/dev/null 2>&1 && pylint example.py || echo "pylint not found, skipping linting"
	@command -v flake8 >/dev/null 2>&1 && flake8 example.py || echo "flake8 not found, skipping linting"

clean:
	rm -rf __pycache__/
	rm -f *.pyc
	rm -f *.pyo