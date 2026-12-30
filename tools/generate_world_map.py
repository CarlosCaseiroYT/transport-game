import json

# Data from https://github.com/nvkelso/natural-earth-vector
INPUT_FILE = "assets/maps/source/ne_110m_admin_0_countries.geojson"
OUTPUT_FILE = "assets/maps/generated/world_map.c"

points = []
polygons = []
countries = []

def add_polygon(ring):
    first_point = len(points)

    for lon, lat in ring:
        points.append((lon, lat))

    polygons.append({
        "first": first_point,
        "count": len(ring)
    })


def parse_geometry(geometry):
    geo_type = geometry["type"]
    coordinates = geometry["coordinates"]

    first_polygon = len(polygons)

    if geo_type == "Polygon":
        polygon_list = [coordinates]

    elif geo_type == "MultiPolygon":
        polygon_list = coordinates

    else:
        return first_polygon, 0

    for polygon in polygon_list:
        for ring in polygon:
            add_polygon(ring)

    return first_polygon, len(polygons) - first_polygon

def parse_country(feature):
    props = feature["properties"]

    first_polygon, polygon_count = parse_geometry(
        feature["geometry"]
    )

    bbox = feature.get("bbox", [0, 0, 0, 0])

    countries.append({
        "name": props.get("NAME_EN", props.get("ADMIN", "Unknown")),
        "iso": props.get("ISO_A3", "---"),
        "first": first_polygon,
        "count": polygon_count,
        "bbox": bbox
    })


def generate_c_string(value):
    return json.dumps(str(value), ensure_ascii=True)


def generate_c_file(file):
    file.write('#include "src/map/map_types.h"\n\n')

    file.write("const MapPoint worldPoints[] = {\n")

    for x, y in points:
        file.write(f"    {{{x:.6f}f, {y:.6f}f}},\n")

    file.write("};\n\n")

    file.write("const MapPolygon worldPolygons[] = {\n")

    for polygon in polygons:
        file.write(
            f"    {{{polygon['first']}, "
            f"{polygon['count']}}},\n"
        )

    file.write("};\n\n")

    file.write("const MapCountry worldCountries[] = {\n")

    for i, country in enumerate(countries):
        min_x, min_y, max_x, max_y = country["bbox"]

        file.write(
            "    {\n"
            f"        {i},\n"
            f"        {generate_c_string(country['name'])},\n"
            f"        {generate_c_string(country['iso'])},\n"
            f"        {country['first']},\n"
            f"        {country['count']},\n"
            f"        {min_x:.6f}f, {min_y:.6f}f,\n"
            f"        {max_x:.6f}f, {max_y:.6f}f\n"
            "    },\n"
        )

    file.write("};\n\n")

    file.write(
        f"const unsigned int worldPointCount = {len(points)};\n"
    )

    file.write(
        f"const unsigned int worldPolygonCount = {len(polygons)};\n"
    )

    file.write(
        f"const unsigned int worldCountryCount = {len(countries)};\n"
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
    print(f"Polygons: {len(polygons)}")
    print(f"Points: {len(points)}")
    