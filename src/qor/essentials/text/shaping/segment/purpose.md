qor_textshaping segmentation subsystem.

Character classification: the grapheme break classes, states and transition table (UAX #29), and the syllabic classifications for Indic, Myanmar and Khmer plus the USE model, with their state transition tables (classification.h/.cpp). These machines decide where grapheme clusters and syllable clusters begin and end.

The break engine (break_engine.h/.cpp) applies those classes to incoming codepoints and records grapheme, word, line, script, direction and paragraph breaks. The break entry points (break_entry.cpp) begin a break state or break an entire string in one shot, and text-property guessing (text_properties.cpp) guesses a text's script and direction by running the engine.

This subsystem is internal to qor_textshaping today, but under the accepted decision D-1 (docs/qor_text_opportunities.md, 21 Dec 2026) it is carved out into a new qor_textsegment module. The shaping engine already calls the break engine, so qor_textshaping will link qor_textsegment, and qor_text will link qor_textsegment instead of qor_textshaping — making it the module boundary for String-level segmentation.