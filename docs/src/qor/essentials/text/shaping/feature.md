# feature contract

`feature_t` is a placeholder in namespace `qor::qb`: an empty class
intended to carry an OpenType shaping feature — tag and parameters —
from the caller into the shaping pipeline.

## Contract

There is currently no payload: the type holds no data. The shaping entry
point accepts a vector of these, so the placeholder fixes the shape of
the feature channel but not its content. Any real feature representation
must be added before shaping can distinguish features; code that builds
a feature vector today is building a vector of empty objects.