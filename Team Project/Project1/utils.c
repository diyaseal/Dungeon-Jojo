//Elizabeth Neo
#include <math.h>
#include "cprocessing.h"
#ifndef CP_PI
#define CP_PI 3.14159265358979323846f
#endif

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

// Check if click is inside a rectangular area
int IsAreaClickedAdvanced(float area_center_x, float area_center_y, float area_width, float area_height, float rotation_degrees, float corner_radius, float click_x, float click_y)
{
    // Step 1: Translate click position relative to area center
    float translated_x = click_x - area_center_x;
    float translated_y = click_y - area_center_y;

    // Step 2: Rotate the click point back by negative rotation
    float rotation_radians = -rotation_degrees * CP_PI / 180.0f;
    float cos_angle = cosf(rotation_radians);
    float sin_angle = sinf(rotation_radians);

    float rotated_x = translated_x * cos_angle - translated_y * sin_angle;
    float rotated_y = translated_x * sin_angle + translated_y * cos_angle;

    // Step 3: Check if point is inside the rectangle (without rotation)
    float half_width = area_width / 2.0f;
    float half_height = area_height / 2.0f;

    // Check if outside main rectangle bounds
    if (rotated_x < -half_width || rotated_x > half_width ||
        rotated_y < -half_height || rotated_y > half_height)
    {
        return 0; // Outside main bounds
    }

    // Step 4: Check rounded corners (pixelated style)
    float abs_x = fabsf(rotated_x);
    float abs_y = fabsf(rotated_y);

    // Check if in corner region
    if (abs_x > half_width - corner_radius && abs_y > half_height - corner_radius)
    {
        // In corner region - check if outside the cut-off corner
        return 0; // Pixelated corners are cut off
    }

    return 1; // Inside the button
}

// Check if click is inside a circle
int IsCircleClicked(float circle_center_x, float circle_center_y, float diameter, float click_x, float click_y)
{
    float radius = diameter / 2.0f;

    // Distance from click point to circle center
    float dx = click_x - circle_center_x;
    float dy = click_y - circle_center_y;
    float distance = sqrtf(dx * dx + dy * dy);

    if (distance <= radius)
    {
        return 1; // Inside circle
    }
    return 0; // Outside circle
}

int AreCirclesIntersecting(float c1_x, float c1_y, float r1, float c2_x, float c2_y, float r2)
{
    // Calculate distance between centers
    float dx = c2_x - c1_x;
    float dy = c2_y - c1_y;
    float dSquared = dx * dx + dy * dy;

    // Calculate sum of radius c1, c2
    float sumRad = r1 + r2;
    float sumRadSquared = sumRad * sumRad;

    // Circles intersect if distance between centers <= sum of radii
    if (dSquared <= sumRadSquared) {
        return 1;
    }
    return 0;
} 
