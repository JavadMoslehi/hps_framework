# HPS Repository Instructions

This project's authoritative engineering handoff is
[docs/AI_HANDOFF.md](docs/AI_HANDOFF.md). Read it and
[docs/naming-conventions.md](docs/naming-conventions.md) before modifying code.

- Freestanding-first, no mandatory libc or OS for production Core.
- Maintain strict ISO C89 baseline and C++98 interoperability.
- Run `python3 tools/build_matrix.py --c89-only` before `--all`.
- Use `hps_*_t` for public types, `_s`/`_u`/`_e` tags, `_fn_t` for
  function-pointer typedefs, `HPS_*` for macros/enum values, `hps_*`
  for external functions.
- Treat public API changes as compatibility events; update tests and docs.
- Never claim a matrix or no-libc check passed without executing it.
- Preserve local changes; do not commit/push without user authorization.
