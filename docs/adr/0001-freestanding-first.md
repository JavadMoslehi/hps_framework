# ADR-0001: Freestanding-first Core

- Status: Accepted as proposed architecture; implementation incomplete.
- Decision: Core must compile without hosted services and must not
  require libc functions or OS APIs for every explicitly supported target.
- Consequence: Hosted adapters are optional and layered above Core.
- Consequence: Compile-only `-ffreestanding` tests are necessary but not
  sufficient; actual no-libc linking and target tests are release evidence.
- Consequence: Types absent on a target are conditional capabilities,
  never fabricated behind ABI-incompatible typedefs.
- Revisit when: A target/toolchain cannot satisfy the stated ABI contracts.
