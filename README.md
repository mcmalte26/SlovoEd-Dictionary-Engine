# SlovoEd Dictionary Engine

C++ dictionary engine based on the Paragon Slovoed CE SDC engine, with additional compatibility fixes for commercial `.sdc` dictionaries.

## Upstream Base

This repository starts from the open-source Paragon engine:

- https://github.com/dictcore/paragon_slovoed_ce/tree/master/slovoed/libraries/shdd.engine.components.sdc/Engine

## Project Goal

Provide a clean, documented engine variant that:

- keeps the upstream architecture and behavior where possible
- adds compatibility for commercial SDC data encountered in real dictionary packages
- preserves a step-by-step Git history showing how compatibility was implemented

## Key Compatibility Work

Compared to the upstream import, this repository includes focused changes for commercial dictionary support:

- Added compression method constants and input wiring for non-text methods (`1` and `2`)
- Added decoder input implementations for CharChain/CountChars resources
- Hardened QA-table initialization against malformed/non-standard article QA resources
- Added no-QA fallback behavior for article translation (sequential scan fallback)
- Avoided eager list initialization during registration setup when it can break open flow
- Improved morphology format detection and initialization behavior

These changes are intended to let the engine open and render dictionaries that fail on the stock open-source baseline.

## Repository Structure

- `Morphology/` - morphology data implementations and format handlers
- `Speex/` - bundled speech codec sources used by the engine
- `Sld*.cpp` / `Sld*.h` - core dictionary engine subsystems
- `Makefile.sources` - source manifest used by surrounding build systems

## Build Notes

This folder is an engine source tree, not a standalone app. It is typically built as part of a host project that links the engine sources.

If you build it separately, make sure your build includes:

- all `Sld*.cpp` sources required by your target
- all `Morphology/*.cpp` sources if morphology features are needed
- Speex C sources from `Speex/` with C linkage (compile as C, not C++)

## History and Attribution

- The first commit is a direct upstream-source import.
- Following commits apply compatibility changes incrementally.

Please keep upstream attribution and applicable license notices when redistributing or deriving from this code.
