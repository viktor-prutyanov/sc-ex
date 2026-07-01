SHELL := /bin/bash
.DEFAULT_GOAL := help

ROOT := $(CURDIR)
BUILD_DIR ?= $(ROOT)/build
CXX ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wno-unused-variable -Wno-unused-but-set-variable
SCFLAGS ?= $(shell pkg-config --cflags --libs systemc 2>/dev/null || echo -lsystemc)
TIMEOUT ?= 20

EX ?= all
MODE ?= user

EXERCISES := $(notdir $(sort $(wildcard $(ROOT)/exercises/*)))

define resolve_exercise
$(strip $(shell q='$(1)'; \
if [[ "$$q" =~ ^[0-9]+$$ ]]; then q=$$(printf '%02d' "$$((10#$$q))"); fi; \
for d in "$(ROOT)"/exercises/*; do \
    b=$$(basename "$$d"); \
    if [[ "$$b" == "$$q" || "$$b" == "$${q}_"* ]]; then printf '%s' "$$b"; exit 0; fi; \
done))
endef

SELECTED = $(if $(filter all,$(EX)),$(EXERCISES),$(call resolve_exercise,$(EX)))
MODE_NAME = $(if $(filter ref,$(MODE)),ref,user)
SRC_ROOT = $(if $(filter ref,$(MODE_NAME)),$(ROOT)/solutions,$(ROOT)/exercises)
BIN_SUFFIX = $(if $(filter ref,$(MODE_NAME)),ref,user)
TAG = $(if $(filter ref,$(MODE_NAME)), (reference),)

.PHONY: help list check check-ref check-all check-all-ref all-ref build-one run-one clean

help:
	@echo "SystemC exercise runner"
	@echo
	@echo "Usage:"
	@echo "  make check EX=03              Build and run exercise 03"
	@echo "  make check EX=03_ports_signals"
	@echo "  make check-all                Build and run all exercise solutions"
	@echo "  make check-ref EX=03          Build and run reference solution 03"
	@echo "  make check-all-ref            Build and run all reference solutions"
	@echo "  make clean                    Remove build artifacts"
	@echo
	@echo "Variables:"
	@echo "  CXX=g++                       Compiler"
	@echo "  CXXFLAGS='...'                Compiler flags"
	@echo "  SCFLAGS='...'                 SystemC compile/link flags"
	@echo "  TIMEOUT=20                    Per-test timeout in seconds"

list:
	@printf '%s\n' $(EXERCISES)

check:
	@if [[ -z "$(SELECTED)" ]]; then \
	    echo "No exercise matches '$(EX)'"; \
	    exit 1; \
	fi
	@fail=0; \
	for ex in $(SELECTED); do \
	    echo "==================== $$ex$(TAG) ===================="; \
	    mkdir -p "$(BUILD_DIR)"; \
	    srcdir="$(SRC_ROOT)/$$ex"; \
	    bin="$(BUILD_DIR)/$${ex}_$(BIN_SUFFIX)"; \
	    if ! $(CXX) $(CXXFLAGS) -I "$$srcdir" -I "$(ROOT)/common" \
	            "$(ROOT)/exercises/$$ex/test.cpp" $(SCFLAGS) -o "$$bin" \
	            2> "$(BUILD_DIR)/$$ex.build.log"; then \
	        echo "  BUILD FAILED:"; \
	        sed 's/^/    /' "$(BUILD_DIR)/$$ex.build.log"; \
	        echo; \
	        fail=1; \
	        continue; \
	    fi; \
	    timeout "$(TIMEOUT)" "$$bin"; rc=$$?; \
	    if [[ $$rc -eq 124 ]]; then \
	        echo "  TIMED OUT after $(TIMEOUT)s (likely an infinite loop: a process that never"; \
	        echo "  waits, or blocking forever). RESULT: FAIL"; \
	    fi; \
	    echo; \
	    if [[ $$rc -ne 0 ]]; then fail=1; fi; \
	done; \
	if [[ "$(EX)" == "all" ]]; then \
	    if [[ $$fail -eq 0 ]]; then echo "ALL EXERCISES: PASS"; \
	    else echo "SOME EXERCISES: FAIL"; fi; \
	fi; \
	exit $$fail

check-ref: MODE := ref
check-ref: check

check-all: EX := all
check-all: MODE := user
check-all: check

check-all-ref all-ref: EX := all
check-all-ref all-ref: MODE := ref
check-all-ref all-ref: check

build-one:
	@mkdir -p "$(BUILD_DIR)"
	@srcdir="$(SRC_ROOT)/$(EX)"; \
	bin="$(BUILD_DIR)/$(EX)_$(BIN_SUFFIX)"; \
	if ! $(CXX) $(CXXFLAGS) -I "$$srcdir" -I "$(ROOT)/common" \
	        "$(ROOT)/exercises/$(EX)/test.cpp" $(SCFLAGS) -o "$$bin" \
	        2> "$(BUILD_DIR)/$(EX).build.log"; then \
	    echo "  BUILD FAILED:"; \
	    sed 's/^/    /' "$(BUILD_DIR)/$(EX).build.log"; \
	    exit 2; \
	fi

run-one:
	@echo "==================== $(EX)$(TAG) ===================="
	@$(MAKE) --no-print-directory build-one EX="$(EX)" MODE="$(MODE_NAME)"
	@bin="$(BUILD_DIR)/$(EX)_$(BIN_SUFFIX)"; \
	timeout "$(TIMEOUT)" "$$bin"; rc=$$?; \
	if [[ $$rc -eq 124 ]]; then \
	    echo "  TIMED OUT after $(TIMEOUT)s (likely an infinite loop: a process that never"; \
	    echo "  waits, or blocking forever). RESULT: FAIL"; \
	fi; \
	echo; \
	exit $$rc

clean:
	@rm -rf "$(BUILD_DIR)"
