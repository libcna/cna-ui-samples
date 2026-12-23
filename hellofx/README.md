# hellofx

The FXML variant of the "Hello World" of [openjfx/samples](https://github.com/openjfx/samples)
(`CommandLine/Modular/Maven/hellofx`, commit `605de7f`, BSD 3-Clause License of Gluon, see `LICENSE`): a button that
writes "Hello World!" into a label, loaded from an FXML document with a controller and a style sheet.

- `java/` holds the original sources, `resources/` the FXML document and the style sheet, which the port loads as they are.
- `src/MainApp.cpp` is `MainApp.java` and `FXMLController.java`. C++ has no reflection, so the controller lists what Java
  marks with `@FXML`, under the name of its Java class, which `scene.fxml` names.
