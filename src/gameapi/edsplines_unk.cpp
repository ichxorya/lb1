// gameapi/edsplines_unk.cpp: placed by tools/new.py; file name unproven.

#include "../nu2api/nucore/common.h"
#include <stddef.h>
#include <string.h>

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nuvec.h"
typedef nuvec_s NUVEC;
typedef struct nugspline_s {
  i16 length;
  i16 pt_size;
  char *name;
  NUVEC *pts;
} NUGSPLINE;
// Stand-in for 0x005af8c0 (lives in utilities_unk.cpp). OutSideSplineArea was
// compiled with its body in sight: VC8 then knows it writes none of the points
// and keeps end.x in a register across the call. Inline, so this copy adds no
// second strong symbol.
__declspec(noinline) inline i32 LineIntersectXY(NUVEC *a, NUVEC *b, NUVEC *c,
                                                NUVEC *d, NUVEC *first,
                                                NUVEC *second) {
  f32 t_numerator =
      (d->x - c->x) * (a->y - c->y) - (d->y - c->y) * (a->x - c->x);
  f32 t_denominator =
      (d->y - c->y) * (b->x - a->x) - (d->x - c->x) * (b->y - a->y);
  f32 u_numerator =
      (b->x - a->x) * (a->y - c->y) - (b->y - a->y) * (a->x - c->x);
  f32 u_denominator =
      (d->y - c->y) * (b->x - a->x) - (d->x - c->x) * (b->y - a->y);
  f32 t;
  f32 u;

  if (t_numerator == 0.0f && t_denominator == 0.0f && u_numerator == 0.0f &&
      u_denominator == 0.0f) {
    return 0;
  }
  if (t_denominator == 0.0f || u_denominator == 0.0f) {
    return 0;
  }
  t = t_numerator / t_denominator;
  u = u_numerator / u_denominator;
  if (first != NULL) {
    first->x = (b->x - a->x) * t + a->x;
    first->y = (b->y - a->y) * t + a->y;
  }
  if (second != NULL) {
    second->x = (d->x - c->x) * u + c->x;
    second->y = (d->y - c->y) * u + c->y;
  }
  return t >= 0.0f && t <= 1.0f && u >= 0.0f && u <= 1.0f;
}

struct SPLINEPOS_s {
  nugspline_s *spline;
  i16 segment;
  u8 looping;
  u8 finished;
  f32 distance;
  f32 segment_length;
  nuvec_s position;
  f32 along;
};
extern const f32 g_unk00851344;
extern const f32 g_unk0085eab8;
f32 XZLinesClosest(NUVEC *a0, NUVEC *a1, NUVEC *b0, NUVEC *b1, f32 *ta,
                   f32 *tb);
void MoveSplinePosition(SPLINEPOS_s *position, f32 distance);
f32 NuVecDist(nuvec_s *v0, nuvec_s *v1, nuvec_s *d);
float NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

// Nearest control point of a spline to a position.
// FUNCTION: LEGOBATMAN 0x005b0510
void Unk005b0510(nuvec_s *origin, SPLINEPOS_s *result, nugspline_s *spline,
                 i32 looping, i16 first_point, i16 last_point) {
  f32 nearest = g_unk00851344;
  i32 logical_count;
  i32 index;
  i32 stride;
  NUVEC *point;
  NUVEC *current;
  NUVEC *next;
  NUVEC offset;

  if (result == NULL) {
    return;
  }
  memset(result, 0, sizeof(*result));
  if (origin == NULL || spline == NULL || spline->length <= 1) {
    return;
  }
  result->spline = spline;
  result->looping = (u8)looping;
  logical_count = result->looping ? spline->length + 1 : spline->length;
  if (first_point >= 0) {
    index = first_point;
    if (index >= logical_count) {
      return;
    }
  } else {
    index = 0;
  }
  if (last_point < 0) {
    last_point = spline->length;
  } else if (last_point > spline->length) {
    last_point = spline->length;
  }
  point = (NUVEC *)((u8 *)spline->pts + index * spline->pt_size);
  do {
    f32 distance = NuVecDistSqr(origin, point, &offset);
    if (distance < nearest) {
      nearest = distance;
      result->segment = (i16)index;
    }
    point = (NUVEC *)((u8 *)point + result->spline->pt_size);
    index++;
  } while (index < last_point);

  spline = result->spline;
  stride = spline->pt_size;
  current = (NUVEC *)((u8 *)spline->pts + result->segment * stride);
  next = (NUVEC *)((u8 *)spline->pts +
                   ((result->segment + 1) % spline->length) * stride);
  result->distance = 0.0f;
  result->segment_length = NuVecDist(next, current, &offset);
  result->position = *current;
  result->along =
      (NuFdiv(result->distance, result->segment_length) + result->segment) /
      (logical_count - 1);
}

// FUNCTION: LEGOBATMAN 0x005b0690
void GetNearestSplinePos(nugspline_s *sa, i32 loop_a, SPLINEPOS_s *pa,
                         nugspline_s *sb, i32 loop_b, SPLINEPOS_s *pb) {
  f32 closest = g_unk00851344;
  i32 first_count;
  i32 second_count;
  i32 i;
  i32 j;
  i32 first_segment;
  i32 second_segment;
  NUVEC *first_start;
  NUVEC *first_end;
  NUVEC *second_start;
  NUVEC *second_end;
  f32 distance;
  f32 first_fraction;
  f32 second_fraction;
  NUVEC direction;

  memset(pa, 0, sizeof(*pa));
  memset(pb, 0, sizeof(*pb));
  pa->spline = sa;
  pa->looping = (u8)loop_a;
  pb->spline = sb;
  pb->looping = (u8)loop_b;
  if (sa == NULL || sb == NULL || sa->length == 0 || sb->length == 0) {
    return;
  }
  first_count = sa->length;
  if (loop_a) {
    first_count++;
  }
  second_count = sb->length;
  if (loop_b) {
    second_count++;
  }
  for (i = 0; i < first_count - 1; ++i) {
    first_segment = i % sa->length;
    first_start = &sa->pts[first_segment];
    first_end = &sa->pts[(i + 1) % sa->length];
    for (j = 0; j < second_count; ++j) {
      second_segment = j % sb->length;
      second_start = &sb->pts[second_segment];
      second_end = &sb->pts[(j + 1) % sb->length];
      distance = XZLinesClosest(first_start, first_end, second_start,
                                second_end, &first_fraction, &second_fraction);
      if (distance < closest) {
        closest = distance;
        pa->segment = (i16)first_segment;
        pa->distance = first_fraction;
        pb->segment = (i16)second_segment;
        pb->distance = second_fraction;
        if (distance == 0.0f) {
          break;
        }
      }
    }
  }
  first_start = &sa->pts[pa->segment];
  first_end = &sa->pts[(pa->segment + 1) % sa->length];
  pa->segment_length = NuVecDist(first_end, first_start, &direction);
  pa->distance *= pa->segment_length;
  MoveSplinePosition(pa, g_unk0085eab8);
  second_start = &sb->pts[pb->segment];
  second_end = &sb->pts[(pb->segment + 1) % sb->length];
  pb->segment_length = NuVecDist(second_end, second_start, &direction);
  pb->distance *= pb->segment_length;
  MoveSplinePosition(pb, g_unk0085eab8);
}

// FUNCTION: LEGOBATMAN 0x005b0900
i32 OutSideSplineArea(NUVEC *position, NUGSPLINE *spline, NUVEC *edge_end,
                      NUVEC *edge_start, i32 inside) {
  f32 best = 1000000000.0f;
  i32 closest_index;
  i32 count;
  i32 i;
  NUVEC closest;

  if (position == 0 || spline == 0) {
    return 0;
  }
  {
    NUVEC ray_start;
    NUVEC ray_end;
    NUVEC end;
    f32 start_y;
    f32 end_y;
    i32 intersections;
    i32 odd;
    ray_end = *position;
    ray_start = *position;
    start_y = ray_start.y;
    ray_start.y = -ray_start.z;
    ray_start.z = start_y;
    ray_end.z = ray_end.y;
    ray_end.y = 100000.0f;
    end = spline->pts[0];
    end_y = end.y;
    end.y = -end.z;
    end.z = end_y;
    intersections = 0;
    for (i = 1; i < spline->length; ++i) {
      NUVEC start = end;
      f32 next_y;
      end = spline->pts[i];
      next_y = end.y;
      end.y = -end.z;
      end.z = next_y;
      intersections +=
          LineIntersectXY(&ray_start, &ray_end, &start, &end, 0, 0);
    }
    odd = intersections & 1;
    if (inside == 0) {
      if (odd != 0) {
        return 0;
      }
    } else if (odd == 0) {
      return 0;
    }
  }
  closest_index = 0;
  closest = spline->pts[0];
  count = spline->length;
  for (i = 0; i < count - 1; ++i) {
    NUVEC point = spline->pts[i];
    NUVEC delta;
    f32 distance;
    delta.x = point.x - position->x;
    delta.z = point.z - position->z;
    distance = delta.x * delta.x + delta.z * delta.z;
    if (distance < best) {
      closest = point;
      closest_index = i;
      best = distance;
    }
  }
  {
    NUVEC next_point;
    NUVEC previous_point;
    NUVEC start_point;
    i32 previous;
    i32 next;
    NUVEC to_next;
    NUVEC to_previous;
    f32 next_distance;
    f32 previous_distance;
    if (closest_index == 0) {
      next = closest_index + 1;
      previous = count - 2;
    } else if (closest_index == count - 2) {
      next = 0;
      previous = count - 3;
    } else {
      next = closest_index + 1;
      previous = closest_index - 1;
    }
    next_point = spline->pts[next];
    previous_point = spline->pts[previous];
    to_next.x = next_point.x - position->x;
    to_next.z = next_point.z - position->z;
    to_previous.x = previous_point.x - position->x;
    to_previous.z = previous_point.z - position->z;
    next_distance = to_next.x * to_next.x + to_next.z * to_next.z;
    previous_distance =
        to_previous.x * to_previous.x + to_previous.z * to_previous.z;
    if (next_distance < previous_distance) {
      start_point = closest;
      closest = next_point;
    } else {
      start_point = previous_point;
    }
    if (edge_end != 0) {
      *edge_end = closest;
    }
    if (edge_start != 0) {
      *edge_start = start_point;
    }
  }
  return 1;
}
