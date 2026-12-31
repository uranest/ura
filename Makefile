.PHONY: install check dev

# make install LLVM=12, make dev LLVM=12: build with that LLVM
ifdef LLVM
export LLVM_VERSION := $(LLVM)
endif

# Linux and macOS run the POSIX scripts. Windows PowerShell has no sh,
# so those targets call the matching PowerShell scripts.
ifeq ($(OS),Windows_NT)
PS := powershell -NoProfile -ExecutionPolicy Bypass -File

install:
	@$(PS) config/scripts/deps.ps1

check:
	@$(PS) config/scripts/deps.ps1 check

dev:
	@$(PS) config/scripts/dev.ps1
else
install:
	@sh config/scripts/deps.sh

check:
	@sh config/scripts/deps.sh check

dev:
	@bash --rcfile config/scripts/dev.sh -i
endif
