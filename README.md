# CNAUI samples

JavaFX sample applications written by others, ported to C++ with [CNAUI](https://github.com/libcna/cna-ui), the
implementation of the JavaFX API in C++. They are standalone applications that use CNAUI; they are not part of it.
Each one lies in a directory of its own with the original Java sources and their license next to the port, so that the
two can be read side by side.

| Directory | Original | License | What it shows |
|---|---|---|---|
| [`fx-ui-controls`](fx-ui-controls) | [JonathanGiles/fx-ui-controls](https://github.com/JonathanGiles/fx-ui-controls) at `f9bb811` | MIT | every standard control of JavaFX, one sample each, with a console and a panel of settings |
| [`hellofx`](hellofx) | [openjfx/samples](https://github.com/openjfx/samples) at `605de7f`, `CommandLine/Modular/Maven/hellofx` | BSD 3-Clause | an FXML document with a controller and a style sheet |

Only samples under a permissive license (MIT, BSD, Apache 2.0) are ported, and none from the source tree of OpenJFX
(`openjdk/jfx`, which holds Ensemble8 and the Monkey Tester): CNAUI is written without its source, and the samples keep
to the same rule. A repository without a license is not ported either, as nobody may copy it: so far
[jenkov/javafx-examples](https://github.com/jjenkov/javafx-examples).

## Building

The repository expects `cna-ui` next to it, and CNAUI expects its own siblings (`cna`, `sharp-runtime`, `easy-gl`,
`meta-gl`) next to itself; `cna-ui/tools/setup_environment.sh` prepares a machine. The ports need CNAUI from branch
`claude/cnaui-2d-parity` at `e9ad60a` or later: a modifiable list of toggles in a `ToggleGroup` and `addAll` with one
item came from porting them. CNAUI and CNA are built as part of
this project, so the first build takes long.

```sh
CC=gcc-14 CXX=g++-14 cmake --preset default    # or -DCNAUI_ROOT=<path to cna-ui>
cmake --build build --parallel 4
build/fx-ui-controls/fx-ui-controls
```

## Porting

The ports follow `docs/development/porting.md` of CNAUI: the statements are in the order of the original, and where C++ or
CNAUI forces a difference, a comment at that place says why.
