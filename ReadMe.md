# CityTransit

CityTransit is a C++ project that finds the shortest driving route between places in Karachi using Dijkstra's algorithm.

![CityTransit route map](Thumbnail.png)

## Project Structure

```text
main.cpp                 Application entry point and route data export
graph.cpp / graph.h      Road graph, CSV loading, and coordinate utilities
route.cpp / route.h      Dijkstra shortest-route implementation
places.cpp / places.h    Place data loading
menu.cpp / menu.h        District, town, and place selection
state.h / types.h        Shared application state and data types
Karachi_Roads.csv        Karachi road network data
Karachi_Places.csv       Place names, districts, towns, and coordinates
map.html                 Leaflet map for displaying the route
```

## R&D Plan

1. Collect Karachi road and place data from [OSM Boundaries](https://osm-boundaries.com/map) and store it in CSV files.
2. Load the road data and build a weighted adjacency-list graph.
3. Let the user select a source and destination by district, town, and place.
4. Find the nearest road nodes and calculate the shortest route with Dijkstra's algorithm.
5. Export the route data as JSON and display it with [Leaflet](https://leafletjs.com/examples/quick-start/).
