# Assist Utilities

Assist Utilities collects small, reusable components shared by scientific workflows. It keeps common conversions, timing helpers and UI adapters out of domain-specific plugins.

The package is split into a core utility module plus optional OpenGL, widget and node-editor integrations. Projects can therefore depend on the non-visual utilities without pulling in a graphical stack, and add the visual modules only when needed.

Use these components as building blocks around acquisition, processing, simulation and visualisation plugins rather than reimplementing general graph operations in each project.

## License

This public ASSIST module is distributed under the MIT License.
