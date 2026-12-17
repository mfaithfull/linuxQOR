# Semantic UI

Breaking down the problem of describing a UI once and having it run on a serial console, in a terminal, on a desktop or in a browser, from the same code base, while looking good and performing well in each case.

From a single UI description we need to generate radically different runtime behaviour across multiple dimensions: Hardware, Operating system, UI Toolkit, Renderer and User preferences|configuration while maintaining identical core application behaviour.

## To achieve this we should split the problem into layers.

### The primary inputs:
Semantic UI description
Current configuration and user preferences
Current measured hardware, display and input devices
Current measured toolkit availability
Current renderer availability

### From the inputs we build:
A UI state machine where each state describes the interations available to the user and the state transitions that will occur under each possible interaction. This is the digital representation of the UI storyboard that controls UI flow

A toolkit mapping that maps semantic UI choices and choice groups to available UI toolit controls|widgets like buttons, lists, and edit controls. Maps semantic UI feedback to UI elements such as static text, charts or audio.

A layout engine choice and configuration which generates the toolkit and display environment specific layout for each UI state on demand. On a desktop this might be the toolkits native layout engine. In a browser it would be builtin HTML layout engine. On a terminal or a Vulkan surface it would need to be a custom layout engine.

A Style which feeds into the layout engine, chooses Toolkit configuration options such as colours and refelects the configuration and user preferences. A Style is more than just colour choice. It might affect spacing, widget choices and even how many widgets are displayed at once. In a browser environment is must map down to CSS as that's all we have. In a terminal it's limited by the terminal capabilities. The sematic level description should be interms of things like display density, palette size and decoration level

A presentation adapter which interacts with the Toolkit and the renderer to produce displayed output

An input adapter which adapts events from the Toolkit and input devices turning them into presentation state updates.

### At runtime we have these layers of state:

Semantic UI static description state

Configuration and selection state such as which Toolkit, display size, user colourfulness preference.

Interactive state machine state. Where we on on the UI storyboard

Layout state. The complete current widget layout|HTML page state for the toolkit with style data

The presentation state. The momentary interaction state of item highlight, mouse hover, keyboard state and animation frame within the toolkit or browser

Event queue state for events raised from the toolkit. This would be handled by the browser or a GUI event loop on a desktop for example

Application command queue for toolkit|input events that reach beyond the UI to the internal domain API

## The simplest end to end implementation

Read a simplified Semantic UI description from a JSON file

Determine that we only have std console available as our toolkit

Build a state machine from the UI description to control interaction flow

Configure a console layout engine and style which determines how feedback and choices are displayed as text e.g. is a menu item|< highlight item >| item or is it one item per line with *item* marking the highlight

Run the state machine

    Feed the current UI description state into the Style and Layout engine

    Use the resulting layout to generate toolkit state, in this case a character stream

    Get input, poll std::cin

    Update the presentation state from the toolkit, std::cout << character stream

    Update the presentation state from the input state, output the input character and filter for application feedback, e.g. return key selects current item

    Application events, such as selection, drive the state machine

## The browser scenario

Read a Semantic UI description from a JSON file

Determine from static configuration that we're running as a web backend so the remote browser is our toolkit and io device

Build a state machine from the UI description to control interaction flow

Configure an HTML layout engine and CSS style generator which determines how feedback and choices are displayed as HTML elements

Run the state machine

    Feed the current UI description state into the Style and Layout engine

    Use the resulting layout to generate toolkit state, in this case an HTML DOM template, CSS files, Web Assembly to handle in browser interaction loop

    Get input, receive HTTP Request

    Request data, query parameters, form data, drives the state machine

    Update the toolkit state, Return HTML/CSS/WASM generated from the DOM template

    The browser handles the presentation update and actual user interaction


## Interaction loops

In may seem that the use interation loop and therefore the order in which things need to be done is different between a terminal UI and a broswer for example but this is only because we do initial output first on a TUI and only do output on request for a Web Server. However if we were to generate our default (no parameter) HTML page and cache it first then the browser loop becomes output, input, process exactly as the console or GUI loop is.

## Common elements

There are some general algorithms and components that we should be able to share and reuse across multiple combinations of UI dimension. For example layout algorithms. We can abstract the FlexBox layout algorithm used by browsers for HTML content and use it to layout terminal UIs and GUI widget on desktop or mobile display. Event queues, the semantic UI description itself, its parser and, object model are all common.

## Leveling up

The gap in functionality between a simple console and full browser UI could make it very difficult to present the 'same' UI on both. To mitigiate this we should over engineer our console/TUI components somewhat to present a similarly sophisticated toolkit and rendering interface to what we might get on a desktop GUI toolkit. The TUI implementations may be internally simple but the enhanced interface will help to reduce the adaptation friction.
