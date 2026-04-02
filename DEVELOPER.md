# Developer Guide

## How to generate it

The developer guide is generated from `compiler/Doxyfile` using Doxygen. To generate the documentation, run the following command from the repository root:

```bash
cd compiler
doxygen Doxyfile
```

This will create a `docs` directory containing the generated documentation in HTML format. You can open `docs/index.html` in a web browser to view the developer guide.