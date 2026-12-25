# Matching decompilation of Grandia II (USA, SLUS_201.94).
# Run inside the build container: tools/docker.sh make <target>, or from
# another machine tools/remote.sh make <target>.

DISC ?=

all: setup

setup:
	python3 tools/setup.py "$(DISC)"
	tools/get_compilers.sh

.PHONY: all setup
