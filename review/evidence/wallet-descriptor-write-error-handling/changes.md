# Changes and sources — Handle WriteDescriptor failures and persist next_index in descriptor wallet paths

GetNewDestination, ReturnDestination and TopUpWithDB discard WriteDescriptor failures after mutating memory, and GetReservedDestination writes the index even on error. MarkUnusedAddresses advances next_index without persisting it, so a locked TopUp failure loses the update. Add error handling and persistence.

| File | Reason | Findings |
| --- | --- | --- |
| `src/wallet/scriptpubkeyman.h` | Documents that WriteDescriptor failures are not surfaced to callers; the behavioral fix needs the untruncated .cpp, which was not available. | [FND-323199](https://shrincs.review/findings/FND-323199/) · [FND-323479](https://shrincs.review/findings/FND-323479/) |