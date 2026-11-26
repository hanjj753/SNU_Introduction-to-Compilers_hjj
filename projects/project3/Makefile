PYTHON = python3
# Pass the optional test name as data, without inserting it into a shell command.
export CASE

# Submission paths are relative to this project. Directories include their contents.
SUBMIT_NAME := project3
SUBMIT_FILES := src student-tests **/report.pdf
SUBMIT_OPTIONAL :=
SUBMIT_EXCLUDE := src/*.o src/*.d src/*.a src/*.so src/lex.yy.c src/subc src/*.tab.c src/*.tab.h src/*.output
SUBMIT_BUILD_DIR := src
SUBMIT_BUILD_TARGET := all
SUBMIT_BUILD_OUTPUTS := src/subc
# Prefer the copy bundled with a standalone project ZIP; use the environment
# package's shared helper when working in the course workspace.
SUBMIT_TOOL := $(if $(wildcard scripts/submit.py),scripts/submit.py,../../scripts/submit.py)

.PHONY: all clean test test-student submit
all:
	$(MAKE) -C src all

test: all
	$(PYTHON) tests/test.py

test-student: all
	$(PYTHON) tests/test.py --suite student

submit:
	@test -n "$(STUDENT_ID)" || { echo "Usage: make submit STUDENT_ID=1234-56789" >&2; exit 1; }
	@test -f "$(SUBMIT_TOOL)" || { echo "Submission tool missing. Expected scripts/submit.py in this project or ../../scripts/submit.py in the environment package." >&2; exit 1; }
	@$(PYTHON) tests/test.py --check-student-layout || echo "WARNING: student tests are incomplete; packaging partial work for review."
	@$(PYTHON) "$(SUBMIT_TOOL)" --project-dir "$(CURDIR)" --name "$(SUBMIT_NAME)" --student "$(STUDENT_ID)" \
		$(foreach path,$(SUBMIT_FILES),--file "$(path)") \
		$(foreach path,$(SUBMIT_OPTIONAL),--optional "$(path)") \
		$(foreach path,$(SUBMIT_EXCLUDE),--exclude "$(path)") \
		$(if $(SUBMIT_BUILD_DIR),--build-dir "$(SUBMIT_BUILD_DIR)" --build-target "$(SUBMIT_BUILD_TARGET)") \
		$(if $(SUBMIT_BUILD_DIR),$(foreach path,$(SUBMIT_BUILD_OUTPUTS),--expect "$(path)"))

clean:
	$(MAKE) -C src clean
