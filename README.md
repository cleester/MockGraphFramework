# GraphFramework

This repository contains a small, educational graph/visualization framework written in C++.

## Start here

- GraphFrameworkArchitecture.md — Design overview: MVC split (models vs. renderers), layouts, data/ranges, and the use of Factory, Singleton, and PIMPL in the renderer factory infrastructure.
- ClassHierarchies.md — Visual class trees (models/layouts, renderers, ranges, factories, data) using Mermaid diagrams.
	- Also covers model change notifications that bubble up from `DataRole` to `Graph` with a cause chain.

## Source layout

- src/core — foundational types (ranges, events, factory singleton)
- src/data — datasets and column storage
- src/dataVisualizations/models — chart and layout models
- src/dataVisualizations/renderers — renderers for charts and layouts
- src/dataVisualizations/factories — renderer factories (family 1 and 2)
- src/main.cpp — demo application entry point

See the linked docs above for details and usage.

## Glossary (Key Abstract Types)

- AbstractModel — Root base for all models (visualizations, layouts, graph). Exposes change notification (`onChanged`).
- AbstractDataVisualization — Base for every concrete chart model (shared roles / dataset handling contract).
- AbstractXYDataVisualization — Intermediate base for Cartesian (X/Y) visualizations (Line, Scatter, Bar—treated as XY for axis logic).
- AbstractCircularDataVisualization — Intermediate base for circular / radial charts (e.g., PieChart).
- AbstractLayout — Base for layout models that aggregate visualization models (e.g., `LayoutXY`).
- AbstractDataVisualizationRenderer — Root renderer for both visualization and layout renderers (polymorphic render + range computation hooks).
- AbstractXYDataVisualizationRenderer — Adds helpers for Cartesian range merging / axis expectations.
- AbstractCircularDataVisualizationRenderer — Adds helpers for radial layouts / angular value handling.
- AbstractLayoutRenderer — Base renderer that owns child visualization renderers and coordinates shared axis ranges.
- AbstractBarChartRenderer — Shared logic for bar chart renderer variants (baseline merging, percentage formatting, etc.).
- DataVisualizationRendererFactory (and *1 / *2) — Abstract + concrete factories that instantiate renderer families for models.
- DataVisualizationRendererFactorySingleton — Global access point selecting the active factory implementation (swappable at runtime).

These abstractions decouple model semantics (what to show) from rendering strategy (how to show) and enable alternative renderer “skins” via factory swapping.
