# Runtime Object Hierarchy (Example Scenario)

## Usage scenario
Application code creates a Graph (model) hierarchy and attaches data. The application then creates a GraphRenderer and attaches the Graph. The GraphRenderer dynamically creates a renderer object hierarchy matching the Graph object hierarchy to lay out and render.

## Example runtime object hierarchy
This diagram shows an example in-memory object graph at runtime:
- A Graph holding a LayoutXY and a DataSet.
- The LayoutXY holding two visualization models: BarChart and LineChart.
- A GraphRenderer referencing the Graph.
- A LayoutXYRenderer (chosen by the GraphRenderer) referencing the LayoutXY and holding concrete child renderers (BarChartRenderer, LineChartRenderer) that each point to their respective model.
- Child renderers also share (read-only) access to the same DataSet through their base renderer interface (not expanded here for brevity).
 - Child visualization renderers are created lazily via the active `DataVisualizationRendererFactory` inside `AbstractLayoutRenderer` when the cache is empty or visuals change.

Inheritance context (not fully drawn below):
- Graph derives from AbstractModel.
- LayoutXY derives from AbstractLayout (which derives from AbstractModel).
- BarChart and LineChart derive from AbstractXYDataVisualization → AbstractDataVisualization → AbstractModel.
- BarChartRenderer / LineChartRenderer derive from AbstractXYDataVisualizationRenderer → AbstractDataVisualizationRenderer.
- LayoutXYRenderer derives from AbstractLayoutRenderer → AbstractDataVisualizationRenderer.

```mermaid
classDiagram
  direction TB
  class Graph {
    +layout : LayoutXY
    +dataSet : DataSet
  }

  class LayoutXY {
    +visualizations : (BarChart, LineChart)
  }
  class BarChart
  class LineChart
  class DataSet

  class GraphRenderer {
    +graph : Graph
    +render()
  }

  class LayoutXYRenderer {
    +layout : LayoutXY
    +childRenderers : [...]
    +layout()
    +render()
  }

  class BarChartRenderer {
    +model : BarChart
    +render()
  }

  class LineChartRenderer {
    +model : LineChart
    +render()
  }

  Graph *-- DataSet : owns
  Graph *-- LayoutXY : owns
  LayoutXY o-- BarChart : aggregates
  LayoutXY o-- LineChart : aggregates

  GraphRenderer --> Graph : references
  GraphRenderer --> LayoutXYRenderer : instantiates
  LayoutXYRenderer --> LayoutXY : references
  LayoutXYRenderer o-- BarChartRenderer : composes
  LayoutXYRenderer o-- LineChartRenderer : composes
  BarChartRenderer --> BarChart : references
  LineChartRenderer --> LineChart : references
```

Notes:
- Composition (*) indicates strict ownership (Graph owns its Layout/DataSet).
- Aggregation (o) indicates the Layout aggregates visualization models it does not necessarily exclusively own.
- Renderer references (solid arrow -->) indicate holding a (smart) pointer/reference; lifetime is typically managed outside except where composition is shown.
- This is an example snapshot; additional visualization or layout types would follow the same pattern.
 - Abstract base classes (AbstractDataVisualization, AbstractXYDataVisualization, AbstractLayout, AbstractDataVisualizationRenderer, etc.) are omitted from the diagram for brevity; they provide common interfaces and change-notification plumbing.
 - Sequence: GraphRenderer selects layout renderer → sets DataSet on it → calls layout() (which aligns/creates child renderers and may unify ranges) → then calls render().
 - Factory involvement: `AbstractLayoutRenderer` pulls the active factory from `DataVisualizationRendererFactorySingleton` to construct each child renderer on demand.
