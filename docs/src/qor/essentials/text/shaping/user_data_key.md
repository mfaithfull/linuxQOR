# user_data_key contract

An opaque identity tag in namespace `qor::qb`. `user_data_key_t` exists
so that distinct keys have distinct addresses: keys are compared by
pointer identity, never by value. A single unused placeholder member
guarantees the class is non-empty, so two distinct key objects cannot
share an address.

## Contract

Callers allocate one key object per user-data slot and use its address
as the identifier. No key operations are defined; the type is a tag.