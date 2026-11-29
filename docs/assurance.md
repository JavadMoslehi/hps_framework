# Safety, Security and Regulatory Readiness

HPS is designed to be *assurance-friendly*, not pre-certified. Safety
certification/qualification evaluates a **specific product, target,
process, evidence set and intended use**. Integrators remain responsible
for their own safety case and certification authority requirements.

## Domain-oriented evidence targets

| Domain | Relevant source / framework | HPS contribution, not a certification claim |
| --- | --- | --- |
| Automotive | ISO 26262; MISRA C | Traceable requirements, reviewed deviations, test evidence |
| Avionics | DO-178C / ED-12C | Verifiable design, configuration control, independent review evidence |
| Medical devices | IEC 62304 | Risk-linked requirements, change control and verification evidence |
| Industrial functional safety | IEC 61508 | Defined use assumptions, hazard controls and verification |
| Telecommunications | 3GPP-related system requirements, operator security requirements | Explicit packet/data contracts, performance and robustness tests |
| Space systems | Applicable ECSS project standards | Platform constraints, traceability and qualification artifacts |

Official starting references:

- MISRA C:2025: https://misra.org.uk/misra-c/
- ISO 26262 overview: https://www.iso.org/publication/PUB200262.html
- FAA airborne software: https://www.faa.gov/aircraft/air_cert/design_approvals/air_software
- IEC 62304 edition/amendment: https://webstore.iec.ch/en/publication/22794

MISRA C:2025 identifies language guidance up through C11/C18 and earlier.
The HPS C23 compatibility lane is **not** automatically MISRA C:2025
compliant. Any future compliance report must identify the exact edition,
guideline coverage, analysis tools, configuration and documented deviations.

## Required assurance artifacts before external safety claims

- Applicable standard/version and applicability analysis.
- Safety/security assumptions and intended operating environment.
- Source and binary traceability, requirements coverage and review records.
- Unit/integration/target evidence including negative conditions.
- Static analysis and coding-standard compliance/deviation records.
- Toolchain version, qualification/validation rationale as required.
- Third-party dependencies, SBOM, license and vulnerability response policy.
- Change impact assessment and reproducible release package.
