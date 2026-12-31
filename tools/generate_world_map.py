import json

import numpy as np
import mapbox_earcut as earcut

# Data from https://github.com/nvkelso/natural-earth-vector
INPUT_FILE = "assets/maps/source/ne_110m_admin_0_countries.geojson"
OUTPUT_FILE = "assets/maps/generated/world_map.h"

points = []
indices = []
countries = []

def clean_ring(ring):
    """Removes the last if it is equal to the first."""

    if len(ring) > 1 and ring[0] == ring[-1]:
        ring = ring[:-1]

    return ring

def triangulate_polygon(rings):
    """
    Triangulates a GeoJSON polygon.

    rings[0] = border
    rings[1:] = holes
    """

    vertices = []
    ring_ends = []

    for ring in rings:
        ring = clean_ring(ring)

        if len(ring) < 3:
            return [], []

        vertices.extend(ring)
        ring_ends.append(len(vertices))

    vertices_array = np.array(
        vertices,
        dtype=np.float32
    )

    ring_ends_array = np.array(
        ring_ends,
        dtype=np.uint32
    )

    indices = earcut.triangulate_float32(
        vertices_array,
        ring_ends_array
    )

    return vertices, indices.tolist()

def parse_country(feature):
    properties = feature["properties"]
    geometry = feature["geometry"]

    first_index = len(indices)

    bbox = feature.get("bbox", [0, 0, 0, 0])

    if geometry["type"] == "Polygon":
        polygons = [geometry["coordinates"]]

    elif geometry["type"] == "MultiPolygon":
        polygons = geometry["coordinates"]

    else:
        return

    for polygon in polygons:

        vertices, polygon_indices = triangulate_polygon(polygon)

        if not polygon_indices:
            continue

        point_offset = len(points)

        for x, y in vertices:
            points.append((x, y))

        for index in polygon_indices:
            indices.append(point_offset + index)

    countries.append({
        "name": properties.get("NAME_EN", properties.get("ADMIN", "Unknown")),
        "iso": properties.get("ISO_A3", "---"),
        "first_index": first_index,
        "index_count": len(indices) - first_index,
        "bbox": bbox
    })

def generate_c_string(value):
    return json.dumps(str(value), ensure_ascii=True)


def generate_c_file(file):
    file.write('#include "map_types.h"\n\n')

    file.write("const MapPoint world_points[] = {\n")

    for x, y in points:
        file.write(f"    {{{x:.6f}f, {y:.6f}f}},\n")

    file.write("};\n\n")

    file.write("const int world_indices[] = {\n")

    for i in range(0, len(indices), 12):
        chunk = indices[i:i + 12]
        file.write("    " + ", ".join(map(str, chunk)) + ",\n")

    file.write("};\n\n")

    file.write("const MapCountry world_countries[] = {\n")

    for i, country in enumerate(countries):
        min_x, min_y, max_x, max_y = country["bbox"]

        file.write(
            "    {\n"
            f"        {i},\n"
            f"        {generate_c_string(country['name'])},\n"
            f"        {generate_c_string(country['iso'])},\n"
            f"        {country['first_index']},\n"
            f"        {country['index_count']},\n"
            f"        {min_x:.6f}f, {min_y:.6f}f,\n"
            f"        {max_x:.6f}f, {max_y:.6f}f\n"
            "    },\n"
        )

    file.write("};\n\n")

    file.write(
        f"const unsigned int world_point_count = {len(points)};\n"
    )

    file.write(
        f"const unsigned int world_index_count = {len(indices)};\n"
    )

    file.write(
        f"const unsigned int world_country_count = {len(countries)};\n"
    )


if __name__ == "__main__":

    with open(INPUT_FILE, "r", encoding="utf-8") as file:
        data = json.load(file)

        for feature in data["features"]:
            parse_country(feature)

    with open(OUTPUT_FILE, "w", encoding="utf-8") as file:
        generate_c_file(file)

    print(f"Generated {OUTPUT_FILE}")
    print(f"Countries: {len(countries)}")
    print(f"Indices: {len(indices)}")
    print(f"Points: {len(points)}")
    