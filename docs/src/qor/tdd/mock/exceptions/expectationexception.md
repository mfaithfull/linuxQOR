# exceptions/expectationexception.h contract

The exception for "this call does not match what was registered". It is raised for two
distinct failures: a dispatched call that finds no acceptable registration
(`NoExpectationMatches`) and a registered call whose count exceeds its window
(`ExpectationExceeded`). The message names the function and its argument text and appends
the repository state dump.

Because both failures share one exception type, the report text is the only difference;
tests catching this exception cannot distinguish the causes from the type alone.