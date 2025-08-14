# Class Hierarchies

This document summarizes the key class trees in the framework and how they relate. Diagrams use Mermaid; a short text summary follows each diagram.

## Models and Layouts

```mermaid
classDiagram
class AbstractModel
class AbstractDataVisualization
class AbstractXYDataVisualization
class AbstractCircularDataVisualization
class AbstractLayout
class LayoutXY
class LayoutCircular
class BarChart
class LineChart
class ScatterPlot
class PieChart
class Graph
class DataSet

AbstractModel <|-- AbstractDataVisualization
AbstractModel <|-- AbstractLayout
AbstractModel <|-- Graph
AbstractDataVisualization <|-- AbstractXYDataVisualization
AbstractDataVisualization <|-- AbstractCircularDataVisualization
AbstractXYDataVisualization <|-- BarChart
AbstractXYDataVisualization <|-- LineChart
AbstractXYDataVisualization <|-- ScatterPlot
AbstractCircularDataVisualization <|-- PieChart
AbstractLayout <|-- LayoutXY
AbstractLayout <|-- LayoutCircular

Graph o--> AbstractLayout : owns
Graph o--> DataSet : owns
```

- AbstractModel → AbstractDataVisualization → AbstractXYDataVisualization | AbstractCircularDataVisualization → concrete models: BarChart, LineChart, ScatterPlot, PieChart.
- AbstractModel → AbstractLayout → LayoutXY | LayoutCircular.
- AbstractModel → Graph. Graph owns a Layout and a DataSet.

## Data

```mermaid
classDiagram
class DataSet
class ColumnData

DataSet "1" o--> "*" ColumnData : columns
```

- DataSet holds named ColumnData with a shared row count.
- ColumnData is a homogeneous vector of strings or doubles.

## Data roles in models and layouts

- DataRole is the user-facing API to bind model properties to specific columns in a DataSet (by column name). When you set a DataRole's column name, that model will read its values from the corresponding column.
- Concrete AbstractDataVisualization subclasses generally expose one or more DataRole properties that define where they source their data:
	- Examples: LineChart(category, response), ScatterPlot(x, y), PieChart(category, response), BarChart(category, response).
- Concrete AbstractLayout subclasses may also define DataRole properties when layout-level bindings are needed (for example, axis/category selection, grouping, color/size encodings). This enables layouts to participate in column selection when appropriate.
- Changing a DataRole triggers a change event that bubbles through its owning model and layout up to the Graph, so renderers can react to updated column bindings.

### Example: DataRole usage in a LineChart

```mermaid
classDiagram
class LineChart {
	+DataRole category
	+DataRole response
}
class DataRole
class DataSet
class ColumnData

LineChart ..> DataRole : uses
DataRole ..> DataSet : column identified by name
DataSet "1" o--> "*" ColumnData : columns
```

This example shows a typical pattern: a LineChart exposes two DataRole properties (category and response). Each DataRole is configured with a column name, which is then looked up in the DataSet; the selected ColumnData provides the values used by the renderer.

## Renderers

```mermaid
classDiagram
class AbstractViewRenderer
class AbstractDataVisualizationRenderer
class AbstractXYDataVisualizationRenderer
class AbstractCircularDataVisualizationRenderer
class AbstractLayoutRenderer
class LayoutXYRenderer
class LayoutCircularRenderer
class AbstractBarChartRenderer
class BarChartRenderer1
class BarChartRenderer2
class LineChartRenderer
class ScatterPlotRenderer
class PieChartRenderer
class GraphRenderer

AbstractViewRenderer <|-- GraphRenderer
AbstractDataVisualizationRenderer <|-- AbstractXYDataVisualizationRenderer
AbstractDataVisualizationRenderer <|-- AbstractCircularDataVisualizationRenderer
AbstractDataVisualizationRenderer <|-- AbstractLayoutRenderer

AbstractLayoutRenderer <|-- LayoutXYRenderer
AbstractLayoutRenderer <|-- LayoutCircularRenderer

AbstractXYDataVisualizationRenderer <|-- AbstractBarChartRenderer
AbstractBarChartRenderer <|-- BarChartRenderer1
AbstractBarChartRenderer <|-- BarChartRenderer2
AbstractXYDataVisualizationRenderer <|-- LineChartRenderer
AbstractXYDataVisualizationRenderer <|-- ScatterPlotRenderer

AbstractCircularDataVisualizationRenderer <|-- PieChartRenderer

GraphRenderer ..> AbstractLayoutRenderer : orchestrates
```

- All data visualization and layout renderers derive from AbstractDataVisualizationRenderer.
- GraphRenderer derives from AbstractViewRenderer.
- XY renderers derive from AbstractXYDataVisualizationRenderer.
- Bar chart variants derive from AbstractBarChartRenderer.
- Layout renderers derive from AbstractLayoutRenderer (LayoutXYRenderer, LayoutCircularRenderer).
- PieChartRenderer derives from AbstractCircularDataVisualizationRenderer.
- GraphRenderer is a facade that selects a layout renderer and runs rendering.

## Ranges

```mermaid
classDiagram
class AbstractRange
class NumericRange
class StringRange
class NumericAsStringRange

AbstractRange <|-- NumericRange
AbstractRange <|-- StringRange
StringRange <|-- NumericAsStringRange
```

Renderers use ranges to determine each axis’s kind and its domain (span). Visualization renderers compute ranges from their bound DataSet columns; layout renderers merge child ranges into shared axes and pass those down to children.

Axis kinds:
- Continuous (numeric): NumericRange with finite minimum and maximum values.
- Categorical (non‑continuous/discrete): StringRange (unique labels) or NumericAsStringRange (numeric values canonicalized to strings for discrete buckets).

Domain shape: continuous axes use [min, max]; categorical axes use a set of labels.

Compatibility:
- Compatibility is enforced by renderer implementations. Each visualization type has implicit axis‑kind expectations (by design and usage), and will render only if the layout’s chosen kinds are compatible with its data.
- Examples:
	- BarChart renderer expects a categorical X (categories) and a continuous Y (numeric responses).
	- ScatterPlot renderer can handle categorical or continuous X/Y, but if its X or Y data are strings, it requires a categorical axis for that dimension.

Implementation notes:
- NumericRange: accumulates min/max from numeric columns; supports explicit min/max overrides; getRange() throws if empty and no overrides are set.
- StringRange: accumulates a set of unique category labels from string columns.
- NumericAsStringRange: treats numeric values as discrete categories by converting them to canonical strings.

## Factories and Singleton

```mermaid
classDiagram
class DataVisualizationRendererFactory
class DataVisualizationRendererFactory1
class DataVisualizationRendererFactory2
class DataVisualizationRendererFactorySingleton

DataVisualizationRendererFactory <|.. DataVisualizationRendererFactory1
DataVisualizationRendererFactory <|.. DataVisualizationRendererFactory2

DataVisualizationRendererFactorySingleton o--> DataVisualizationRendererFactory : active factory
```

- DataVisualizationRendererFactory is the abstract factory.
- DataVisualizationRendererFactory1 / DataVisualizationRendererFactory2 are concrete families.
- DataVisualizationRendererFactorySingleton owns the active factory and exposes it globally.


## Notes

- Associations (o-->, ..>) indicate ownership/use, not inheritance.
- Renderers hold shared_ptr<const Model> for their model (e.g., LineChartRenderer -> LineChart).
- Layout renderers compute and propagate axis ranges to their child renderers.

### Event bubbling

- Models expose `onChanged` as `EventT<PropertyChanged>` (see `src/core/Event.h` and `src/core/PropertyChanged.h`).
- Change notifications bubble up: `DataRole` → visualization model (e.g., `BarChart`) → layout (`LayoutXY`/`LayoutCircular`) → `Graph`.
- The `PropertyChanged.cause` field links the previous event, allowing observers at `Graph` to determine the root cause.
