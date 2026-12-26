# ensemble8

The samples of Ensemble8, the sample browser of JavaFX ([openjdk/jfx](https://github.com/openjdk/jfx),
`apps/samples/Ensemble8`, commit `702ab6e`), ported to CNAUI one category after the other. Every source file of the
samples carries the BSD 3-Clause License of Oracle (see `LICENSE`); only that directory of openjdk/jfx was checked out
for the port, nothing of the runtime of JavaFX.

- `java/` holds the original sources of the ported samples, `resources/` the images they load.
- `src/samples/<category>/<Name>App.cpp` is `<Name>App.java`: the class keeps `createContent()` and, where the sample
  animates, `play()` and `stop()`; `start()` and `main()` are left to the browser.
- `src/EnsembleApp.cpp` is not a port: the shell of Ensemble8 needs Lucene for its search and a WebView for its pages.
  It shows the ported samples in a tree whose categories nest as in Ensemble8; `ensemble8 Layout/GridPane` opens one
  at once, and `ensemble8 "--still=Graphics 3d/3D Cubes"` shows the content of one alone in a window of its size with
  its animations stopped, for a picture beside the first frame of the original.
- The properties that a sample names with `@playground` are listed by its port (`playground()`), and the browser shows
  an editor for each, as the shell of Ensemble8 does: a slider for a number, a colour picker for a paint or colour, a
  check box for a flag. Enumerations and lists (the line cap and dashes of the Line sample) get none.

| Category | Ported | Not possible with CNAUI |
|---|---|---|
| Animation | all 13 | |
| Controls | all 38 others | HTMLEditor and WebView: no WebView in CNAUI |
| Graphics 2d | all 30 | |
| Layout | all 8 | |
| Graphics 3d | all 5 | |
| Charts | 16 of 18 | Audio Area Chart and Audio Bar Chart stream an MP4 from oracle.com: CNAUI plays files and has no `AudioSpectrumListener` yet. Curve-Fitted Area Chart and Candle Stick Chart extend `AreaChart` and `XYChart` through their protected API as in JavaFX; compared with JavaFX they differ in 428 and 943 of 200000 pixels (grid lines and shadows) |
| Language | all 6 others | SwingInterop below |
| Scene graph | all 10 | |
| Media | | no MediaView or video in CNAUI |
| Language: SwingInterop | | no Swing in C++ |

Each sample was compared with the original running in JavaFX 21. Known differences:

- The lines that `GridPane.setGridLinesVisible(true)` draws lie where JavaFX draws them, but are blue, JavaFX's grey.
- Colours derived from `-fx-base` come from the style sheet of CNAUI, not from that of JavaFX: the track of a slider in
  the dark tool bar of Styled Tool Bar stays light.
- ListViewCellFactory and Text Formatter write money as in the locale en-US (`$1,922.01`, `($12.34)`): C++ has no
  currency of a locale.
- DatePicker has no menu of locales: the calendar of CNAUI is English and its weeks start on Monday.
- Menu leaves out the part of the original that runs on a Mac only: CNAUI has no system menu bar.
- DialogApp shows the type and message of the exception where Java prints its stack trace.
- SpinnerApp, HorizontalListView, TreeView and TableView use typed controls where Java uses raw ones.
- Image Creation loads its second image from java.com; CNAUI reads images from files only, so it stays empty (it does in
  JavaFX too when the network is closed, as it was for the comparison).
- Colorful Circles moves its circles to random places, so no two runs look alike, in either toolkit.
- Multi-Touch places its pictures at random, so no two runs look alike, in either toolkit.
- Task and Service bind a table's items to the value of a task, null until it has finished: CNAUI shows no rows then, as
  JavaFX does (it crashed before cna-ui d0eafbe). The task runs on a thread of its own, as `new Thread(task).start()` does.
- String Binding parses its date as Java's non-lenient SimpleDateFormat("MM/dd/yyyy") does: digits of any number, the text
  after the date ignored.
- KeyEvent removes the oldest line through the console's items, where Java removes it through the change it is told of:
  the list a change gives in CNAUI is to be read.
- Stage and Advanced Stage keep the stages they open, as Java keeps a shown stage alive.
- FXML Login Demo reads its documents from the resource directory, which stands for the root of the class path that the
  original's `@/ensemble/...` names; its controllers are described in the `TypeRegistry`. As in the original, the pages
  pile up in the group (its `removeAll()` gets no elements).
- 3D Sphere loads four maps of the earth; the checkout of Ensemble8 has two of them, the colours (`earth-d.jpg`) and the
  lights of the night (`earth-l.jpg`). The original stops in `getResource()` without the others; the port leaves the
  bump and specular maps empty, and so did the original for the comparison.
- The playground of the charts reads their lines of `@playground` as they stand (`src/ChartPlayground.hpp`): a slider for
  a number, a field for a text, a check box for a flag, as for the other samples; the sides of axes, legends and titles
  (enumerations) and the data of a chart (a list) get none.
- The charts were compared in their first frames with the originals in JavaFX 21. Their colours are CNAUI's own; the axes
  choose the same ranges and units since CNAUI follows JavaFX's rule for them (c242a80), and the bubbles take the colours
  their style sheet gives (d3115bf), both found by these ports. Bubble Chart and Stock Line Chart draw random data.
- The five samples of Graphics 3d were compared in their first frames, the animations not started, with JavaFX's ES2
  pipeline on Mesa: the same pictures, but for the edges of shapes (3D Sphere showed that CNAUI laid the latitudes of a
  texture on a sphere by angle, where JavaFX lays them by height; fixed in CNAUI). Xylophone plays its notes, unheard
  here without a sound device.
