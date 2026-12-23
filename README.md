# CNAUI samples

JavaFX sample applications written by others, ported to C++ with [CNAUI](https://github.com/libcna/cna-ui), the
implementation of the JavaFX API in C++. They are standalone applications that use CNAUI; they are not part of it.
Each one lies in a directory of its own with the original Java sources and their license next to the port, so that the
two can be read side by side.

| Directory | Original | License | What it shows |
|---|---|---|---|
| [`fx-ui-controls`](fx-ui-controls) | [JonathanGiles/fx-ui-controls](https://github.com/JonathanGiles/fx-ui-controls) at `f9bb811` | MIT | every standard control of JavaFX, one sample each, with a console and a panel of settings |
| [`ensemble8`](ensemble8) | [openjdk/jfx](https://github.com/openjdk/jfx) at `702ab6e`, `apps/samples/Ensemble8` | BSD 3-Clause | the samples of Ensemble8, a category after the other, in a browser of samples |
| [`hellofx`](hellofx) | [openjfx/samples](https://github.com/openjfx/samples) at `605de7f`, `CommandLine/Modular/Maven/hellofx` | BSD 3-Clause | an FXML document with a controller and a style sheet |

Only samples under a permissive license (MIT, BSD, Apache 2.0) are ported. CNAUI itself is written without the source
of OpenJFX; the samples of Ensemble8, which lie in openjdk/jfx under the BSD license, are ported here on the decision of
the owner (2026-12-23), from a checkout of `apps/samples/Ensemble8` alone. Nothing else of openjdk/jfx is ported; the
Monkey Tester would need its own decision once its license is checked. A repository without a license is not ported either, as nobody may copy it: so far
[jenkov/javafx-examples](https://github.com/jjenkov/javafx-examples).

## Building

The repository expects `cna-ui` next to it, and CNAUI expects its own siblings (`cna`, `sharp-runtime`, `easy-gl`,
`meta-gl`) next to itself; `cna-ui/tools/setup_environment.sh` prepares a machine. The ports need CNAUI from branch
`claude/cnaui-2d-parity` at `895cc4c` or later: what porting them showed missing was added there (a modifiable list
of toggles in a `ToggleGroup`, `addAll` with one item, relative `url()` in style sheets, columns of texts showing
other values, nodes in a `TextFlow`, gradients with stops at lengths, blend modes on a Reach device, a `BorderPane`
center that does not fit). CNAUI and CNA are built as part of
this project, so the first build takes long.

```sh
CC=gcc-14 CXX=g++-14 cmake --preset default    # or -DCNAUI_ROOT=<path to cna-ui>
cmake --build build --parallel 4
build/fx-ui-controls/fx-ui-controls
```

## Porting

The ports follow `docs/development/porting.md` of CNAUI: the statements are in the order of the original, and where C++ or
CNAUI forces a difference, a comment at that place says why.
