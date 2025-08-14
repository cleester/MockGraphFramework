## Design overview

This framework separates data, models, layouts, and renderers to keep responsibilities clear and each layer independently testable and extensible.

- Data: `DataSet`, `ColumnData`, and range types under `src/data` and `src/core` encapsulate columnar data and how axes are derived.
- Models: Chart and layout models under `src/dataVisualizations/models` describe “what” to show (roles, fields, layout) but not “how”.
- Renderers: Classes under `src/dataVisualizations/renderers` implement “how” to render models and orchestrate layout.
- Factories: Under `src/dataVisualizations/factories`, renderers are created via an abstract factory, with a singleton that selects which factory family is active.


## MVC in this project (Models vs. Views/Renderers, Controller-like orchestration)

- Model
  - Core model base: `AbstractModel`.
  - Visualization models: `AbstractDataVisualization`, `AbstractXYDataVisualization`, `AbstractCircularDataVisualization`, `BarChart`, `LineChart`, `ScatterPlot`, `PieChart`.
  - Layout models: `AbstractLayout`, `LayoutXY`, `LayoutCircular`.
  - Models hold configuration (e.g., `DataRole` for category/response) and references to the `DataSet`. They do not render.

- View (Renderer)
  - Base: `AbstractDataVisualizationRenderer` and layout base `AbstractLayoutRenderer` (plus `AbstractXYDataVisualizationRenderer`).
  - Concrete renderers: `BarChartRenderer1/2`, `LineChartRenderer`, `ScatterPlotRenderer`, `PieChartRenderer`, and layout renderers `LayoutXYRenderer`, `LayoutCircularRenderer`.
  - Renderers compute axis ranges, validate data, and emit output (currently to stdout). Rendering is decoupled from models and can be swapped via factories.

- Controller-like orchestration
  - `Graph` model aggregates a layout and a dataset; `GraphRenderer` picks the appropriate layout renderer and runs `layout()` then `render()`.
  - Layout renderers orchestrate child visualization renderers and share axis ranges where applicable (e.g., `LayoutXYRenderer`).


## Change notifications (bubbling events)

The model layer exposes structured change events that bubble from leaf changes (e.g., a `DataRole` name update) up to the `Graph`.

- Event primitives
  - `EventT<PropertyChanged>`: payload-based event in `src/core/Event.h`.
  - `PropertyChanged` (in `src/core/PropertyChanged.h`): `{ sourceType, propertyName, cause }` where `cause` links to the previous event in the chain.

- Publishers
  - `AbstractModel`: exposes `onChanged` and a protected `notifyPropertyChanged(propertyName, cause)` helper.
  - `DataRole`: fires `onChanged` with `propertyName = "name"` when its column name changes.
  - Visualization models (e.g., `BarChart`, `LineChart`, `ScatterPlot`, `PieChart`): subscribe to their `DataRole` members and re-fire with their own property names (`"category"`, `"response"`, `"x"`, `"y"`), linking the received `PropertyChanged` as `cause`.
  - Layouts (`LayoutXY`, `LayoutCircular`): subscribe to each child visualization’s `onChanged` and fire with `propertyName = "visualizations"`, passing the child event as `cause`.
  - `Graph`: subscribes to its layout’s `onChanged` and re-fires with `propertyName = "layout"`, passing the layout event as `cause`.

- Observing changes
  - Consumers can listen just at the `Graph` level and inspect `cause` to determine the root cause.
  - Example event chain when a bar chart’s category name changes:
    - `Graph.layout` → `LayoutXY.visualizations` → `BarChart.category` → `DataRole.name` (root cause).

Minimal usage:

```cpp
graph->onChanged.connect([](const PropertyChanged& evt){
  for (auto* cur = &evt; cur; cur = cur->cause.get()) {
    std::cout << cur->sourceType << "." << cur->propertyName << "\n";
  }
});
```


## Data and ranges

- `DataSet` holds named `ColumnData` columns with a consistent row count.
- `ColumnData` is a homogeneous vector (strings or doubles). It can produce an `AbstractRange` describing its distribution.
- Ranges under `src/core`:
  - `NumericRange`: tracks min/max (ignores non-finite values), supports manual overrides.
  - `StringRange`: tracks unique categorical values (unordered).
  - `NumericAsStringRange`: adapts numeric values to canonical strings for categorical axes.


## Renderer factories: Factory + Singleton (+ PIMPL)

- Abstract Factory
  - `DataVisualizationRendererFactory` defines `createRenderer(std::shared_ptr<AbstractDataVisualization>)` returning a `std::unique_ptr<AbstractDataVisualizationRenderer>`.
  - Concrete families:
    - `DataVisualizationRendererFactory1`: maps models to the “family 1” renderers (e.g., `BarChartRenderer1`).
    - `DataVisualizationRendererFactory2`: maps models to an alternative family (e.g., `BarChartRenderer2`).

- Singleton
  - `DataVisualizationRendererFactorySingleton` (in `src/core`) owns the active factory and exposes `getFactory()` and `setFactory(...)`.
  - Default policy instantiates `DataVisualizationRendererFactory1` at startup; clients can switch to `Factory2` at runtime.
  - Used by layout renderers to construct child visualization renderers consistently.

- PIMPL (Pointer to IMPLementation)
  - `DataVisualizationRendererFactorySingleton` uses a private `Impl` struct held by `std::unique_ptr<Impl>` to hide implementation details (active factory pointer, default setup) from the header.
  - Benefits: Reduced rebuilds on changes, cleaner public header, and encapsulated lifetime/ownership of the active factory.


## Layouts

- `AbstractLayout` is the base for layout models; `LayoutXY` and `LayoutCircular` are examples.
- `AbstractLayoutRenderer` caches and manages child visualization renderers, ensuring alignment with the underlying visualization list.
- `LayoutXYRenderer` unifies X/Y ranges across children and applies them back to each child renderer.


## Ownership, errors, and thread-safety (essentials)

- Ownership
  - Models and datasets are managed with `std::shared_ptr` where they’re shared; renderers are typically owned by their parent layout renderer via `std::unique_ptr`.
  - Factories return `std::unique_ptr<AbstractDataVisualizationRenderer>`; the caller assumes ownership.

- Errors
  - Invalid data access throws (e.g., `ColumnData::asNumbers()` on a string column).
  - Render steps validate dataset presence and role typing; invalid cases short-circuit or throw with clear messages.

- Thread-safety
  - The code is not thread-safe by default. Read-only operations on const data structures are safe; mutations require external synchronization.


## Extending the framework

- Add a new chart model
  1. Create a new model in `src/dataVisualizations/models` (e.g., `AreaChart`).
  2. Define its data roles and behavior (usually extend `AbstractXYDataVisualization` or `AbstractDataVisualization`).

- Add a matching renderer
  1. Implement `AbstractDataVisualizationRenderer` (or `AbstractXYDataVisualizationRenderer`) in `src/dataVisualizations/renderers`.
  2. Compute axis ranges, validate, and implement `render()`.

- Wire into factories
  1. Update `DataVisualizationRendererFactory1` and/or `Factory2` to recognize the new model and return the proper renderer.
  2. Optionally add another factory family for a different rendering style.


## Rationale and constraints (short)

- Decoupling via MVC and factories keeps models portable and enables multiple rendering “skins”.
- Range types centralize axis logic, making it easy to share/unify ranges across visualizations.
- The factory singleton plus PIMPL hides creation and selection mechanics while keeping the public headers stable.
