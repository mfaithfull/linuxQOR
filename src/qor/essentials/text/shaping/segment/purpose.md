qor_textshaping segmentation subsystem.

Character classification extracted from qor_textshaping.h: the grapheme break
classes, states and transition table (UAX #29), and the syllabic classifications
for Indic, Myanmar and Khmer plus the USE model, with their state transition
tables. These machines decide where grapheme clusters and syllable clusters
begin and end. The break engine (break_engine.h) applies those classes to
incoming codepoints and records grapheme, word, line, script, direction and
paragraph breaks; the public entry points (break_entry.h) begin a break state or
break an entire string in one shot, and text_properties.h guesses a text's
script and direction by running the engine. Internal to the module, not part of
the exported interface.