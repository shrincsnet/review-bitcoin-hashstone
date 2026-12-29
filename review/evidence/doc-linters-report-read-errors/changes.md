# Changes and sources — Make doc linters report file read errors instead of panicking

Two linters in lint_docs.rs panic when a file read fails, and one panics when Command::status() fails. This hides diagnostics already collected and skips later files. Return Results, accumulate contextual errors with the ordinary lint failures, and print everything at the end.

| File | Reason | Findings |
| --- | --- | --- |
| `test/lint/test_runner/src/lint_docs.rs` | File read errors and a failed spawn of check-doc.py are now returned as contextual error messages (collected across files) instead of panicking, and unit tests cover the read-error path. | [FND-307735](https://shrincs.review/findings/FND-307735/) |