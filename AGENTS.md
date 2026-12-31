# Matplot++

Read these pages of the Contributor Guide before a change:

- [Developer Workflow](docs/src/contributor/developer-workflow.md): the steps of a change
- [Codebase Layout](docs/src/contributor/codebase-layout/index.md): the place of each file
- [Organization](docs/src/contributor/documentation/organization.md): the section of each kind of page
- [Project Invariants](docs/src/contributor/project-invariants/index.md): the rules CI checks

```bash
cmake --preset debug
cmake --build --preset debug --parallel 4
ctest --preset debug
python3 -I utils/lint/lint.py
```
