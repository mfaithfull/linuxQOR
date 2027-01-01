# TestFunc contract

`TestFunc` is the function-pointer type every test case must conform to: a function taking
no arguments and returning nothing.

## Contract

- A test's result is expressed entirely by its effect: returning normally means the case
  passed, throwing `qor::test::failure` (or any other exception) means it failed, and
  assertion macros do the throwing. There is no return value to inspect and no captured
  context — anything a test needs must live in the test body, a fixture or the suite type.
- The type exists so the factory, the registration token and the reporters can agree on
  one callable shape without templates; the runner invokes it directly.