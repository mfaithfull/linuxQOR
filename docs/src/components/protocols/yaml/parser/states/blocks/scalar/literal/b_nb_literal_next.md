# b_nb_literal_next

One `b-nb-literal-next(n)` production: the join break before the next
literal block-scalar line.

## Contract

- The join break enters the text as one line feed (b-as-line-feed).
- Runs `l-nb-literal-text(n)` as its only child.
