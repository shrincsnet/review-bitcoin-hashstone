# Reproduction — Make doc linters report file read errors instead of panicking

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `test/lint/test_runner/src/lint_docs.rs`

## Cited source locations

- `test/lint/test_runner/src/lint_docs.rs:11-183` (`has_copyright_header, lint_copyright_doc, lint_doc_release_note_snippets, lint_doc_args, lint_markdo`) — FND-307735

## Suggested fix for FND-307735

Change `has_copyright_header` to return `Result<bool, String>`. In both file-processing linters, accumulate contextual read errors alongside ordinary validation failures, continue checking subsequent files, and report all collected diagnostics before returning failure. In `lint_doc_args`, convert `Command::status()` errors into contextual `Err(String)` values while retaining the existing handling of unsuccessful child exits.
