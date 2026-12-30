#pragma once

typedef struct {
    float x;
    float y;
} MapPoint;

typedef struct {
    unsigned int first_point;
    unsigned int point_count;
} MapPolygon;

typedef struct {
    unsigned int id;

    const char *name;
    const char *iso;

    unsigned int first_polygon;
    unsigned int polygon_count;

    float minX, minY;
    float maxX, maxY;
} MapCountry;
