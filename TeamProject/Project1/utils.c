#include <math.h>
#include "cprocessing.h"

int IsAreaClicked(float area_center_x, float area_center_y, float area_width, float area_height, float click_x, float click_y)
{
    float left = area_center_x - area_width / 2.0f;
    float right = area_center_x + area_width / 2.0f;
    float top = area_center_y - area_height / 2.0f;
    float bottom = area_center_y + area_height / 2.0f;

    if (click_x >= left && click_x <= right && click_y >= top && click_y <= bottom) {
        return 1;
    }
    return 0;
}

int IsCircleClicked(float circle_center_x, float circle_center_y, float diameter, float click_x, float click_y)
{
    float radius = diameter / 2.0f;
    float dx = click_x - circle_center_x;
    float dy = click_y - circle_center_y;
    float distanceSquared = dx * dx + dy * dy;

    return distanceSquared <= radius * radius;
}

int AreCirclesIntersecting(float c1_x, float c1_y, float r1, float c2_x, float c2_y, float r2)
{
    float dx = c1_x - c2_x;
    float dy = c1_y - c2_y;
    float distanceSquared = dx * dx + dy * dy;

    float sum_of_radius = r1 + r2;
    float sum_of_radius_squared = sum_of_radius * sum_of_radius;

    return (distanceSquared <= sum_of_radius_squared);
}