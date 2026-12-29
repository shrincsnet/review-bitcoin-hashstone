# Recorded evidence — Make doc linters report file read errors instead of panicking

Question: Should the Hashstone doc linters in lint_docs.rs collect file-read and command errors as diagnostics and keep checking the remaining files, rather than panicking?

## FND-307735 — Hashstone doc linters panic on file reads, suppressing diagnostics

- Severity: **low** · Reviews: 2
- Full record: [FND-307735](https://shrincs.review/findings/FND-307735/)

test/lint/test_runner/src/lint_docs.rs converts file-read errors into panics at L12 and L116, preventing two doc linters from reporting accumulated findings or checking subsequent files; L133 also panics on Command::status() errors.

### What is happening

Because both file-processing linters report collected findings only after finishing iteration, a single missing working-tree file or non-UTF-8 tracked file triggers a panic at line 12 or line 116 that discards already-accumulated findings and skips all remaining files. Separately, `lint_doc_args()` converts `Command::status()` spawn errors into a panic instead of a contextual `LintResult` error.

### Why it matters

Low severity: developer-tooling robustness defects with no demonstrated consensus, cryptographic, or security impact, and without claiming runner-wide termination.
