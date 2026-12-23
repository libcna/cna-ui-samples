# fx-ui-controls

The sample application of chapter 3 of "The Definitive Guide to Modern Java Clients with JavaFX" by Jonathan Giles
([JonathanGiles/fx-ui-controls](https://github.com/JonathanGiles/fx-ui-controls), commit `f9bb811`, MIT license, see
`LICENSE`): a list of samples on the left, the chosen sample in the middle with an optional panel of settings on the
right, and a console below.

- `java/` holds the original sources and `ch3styles.css`, which the port uses as it is.
- `src/DemoApp.cpp` is `DemoApp.java`, `src/samples/XDemo.cpp` is `samples/XDemo.java`, `src/model/` the model classes.

Differences, each also noted where it is made:

- The samples are listed by a function, as C++ cannot find the classes of a package; their names are given to the
  constructor of `Sample`, as C++ has no names of classes.
- `SpinnerDemo` uses three spinners of the types `int`, `double` and `std::string` where Java gives one raw `Spinner`
  value factories of these three types in turn.
- `DatePickerDemo` has no hijrah calendar: CNAUI has no `Chronology`.
- `HTMLEditorDemo` says that an `HTMLEditor` needs a `WebView`, which CNAUI does not have.
