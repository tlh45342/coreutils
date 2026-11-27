PYTHON ?= python
.PHONY: all deb clean
all:
	$(PYTHON) tools/build.py compile
deb:
	$(PYTHON) tools/build.py deb
clean:
	$(PYTHON) -c "import shutil; shutil.rmtree('build', ignore_errors=True)"
