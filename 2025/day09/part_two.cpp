#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <utility>
#include <cmath>
#include <array>
#include <algorithm>
#include <climits>

typedef std::pair<long long, long long> coordinate;

bool comp(std::array<long long, 3> &a, std::array<long long, 3> &b)
{
	return (a[2] > b[2]);
}

int orientation(coordinate &start, coordinate &end, coordinate &point)
{
	long long val = (end.second - start.second) * (point.first - start.first) - (point.second - start.second) * (end.first - start.first);

	if (val == 0)
		return 0;
	return (val > 0) ? 2 : 1;
}

bool on_segment(coordinate &start, coordinate &end, coordinate &point)
{
	//is point between end and start
	return (point.first >= std::min(start.first, end.first) &&
			point.first <= std::max(start.first, end.first) &&
			point.second >= std::min(start.second, end.second) &&
			point.second <= std::max(start.second, end.second));
}

bool intersect(coordinate &point, coordinate &big, coordinate &ref1, coordinate &ref2)
{
	long long o1 = orientation (point, big, ref1);	// where is ref1 compared to the point -> big segment
	long long o2 = orientation (point, big, ref2);	// where is ref2 compared to the point -> big segment
	long long o3 = orientation (ref1, ref2, point);	// where is point compared to the ref1 -> ref2 segment
	long long o4 = orientation (ref1, ref2, big);	// where is big compared to the ref1 -> ref2 segment

	// Check if for each point, it is on the other side of the second pair's segment compared to its own pair
	// eg. if point and big are on different sides of the ref1 -> ref2 segment

	//general case
	// if both true, then the segments intersect
	if (o1 != o2 && o3 != o4 )
		return true;

	// specific cases
	if (!o1 && on_segment(point, big, ref1)) return true;
	if (!o2 && on_segment(point, big, ref2)) return true;
	if (!o3 && on_segment(ref1, ref2, point)) return true;
	if (!o4 && on_segment(ref1, ref2, big)) return true;	//ong that shouldn't happen

	return false;
}

//second function only returning when points are strictly intersecting
bool intersect_strict(coordinate &point, coordinate &big, coordinate &ref1, coordinate &ref2)
{
	long long o1 = orientation (point, big, ref1);	// where is ref1 compared to the point -> big segment
	long long o2 = orientation (point, big, ref2);	// where is ref2 compared to the point -> big segment
	long long o3 = orientation (ref1, ref2, point);	// where is point compared to the ref1 -> ref2 segment
	long long o4 = orientation (ref1, ref2, big);	// where is big compared to the ref1 -> ref2 segment
	if (!o1 || !o2 || !o3 || !o4)
		return false;
	return (o1 != o2 && o3 != o4);
}

bool point_in_polygon(std::vector<coordinate> &poly, coordinate &point)
{
	bool inside = false;
	size_t n = poly.size();

	for (size_t i = 0, j = n - 1; i < n; j = i++)
	{
		if (orientation(poly[j], poly[i], point) == 0 && on_segment(poly[j], poly[i], point))
			return true;

		bool yiAbove = (poly[i].second > point.second);
		bool yjAbove = (poly[j].second > point.second);

		if (yiAbove != yjAbove)
		{
			long double xj = poly[j].first;
			long double yj_ld = poly[j].second;
			long double xi = poly[i].first;
			long double yi_ld = poly[i].second;
			long double py = point.second;

			long double x_int = xj + (xi - xj) * (py - yj_ld) / (yi_ld - yj_ld);

			if (x_int == point.first)
				return true;

			if (x_int > point.first)
				inside = !inside;
		}
	}

	return inside;
}

bool in_polygon(std::vector<coordinate> &coordinates, size_t i, size_t j)
{	
	long long minx = std::min(coordinates[i].first, coordinates[j].first);
	long long maxx = std::max(coordinates[i].first, coordinates[j].first);
	long long miny = std::min(coordinates[i].second, coordinates[j].second);
	long long maxy = std::max(coordinates[i].second, coordinates[j].second);

	coordinate c1 = {minx, miny};
	coordinate c2 = {maxx, miny};
	coordinate c3 = {maxx, maxy};
	coordinate c4 = {minx, maxy};
	
	if (!point_in_polygon(coordinates, c1)) return false;
	if (!point_in_polygon(coordinates, c2))	return false;
	if (!point_in_polygon(coordinates, c3)) return false;
	if (!point_in_polygon(coordinates, c4)) return false;

	for (size_t x = 0; x < coordinates.size(); x++)
	{
		size_t y = (x + 1) % coordinates.size();
		if (intersect_strict(coordinates[x], coordinates[y], c1, c2)) return false;
		if (intersect_strict(coordinates[x], coordinates[y], c2, c3)) return false;
		if (intersect_strict(coordinates[x], coordinates[y], c3, c4)) return false;
		if (intersect_strict(coordinates[x], coordinates[y], c4, c1)) return false;
	}
	return true;
}

int main(int argc, char **argv)
{
	std::ifstream file;

	file.open("input", std::fstream::in);
	std::string line;
	std::vector<coordinate> coordinates;
	
	while (getline(file, line))
	{
		std::stringstream is(line);

		long long x, y;
		is >> x;
		is.ignore(1);
		is >> y;
		coordinates.push_back(std::make_pair(x, y));
	}

	std::vector<std::array<long long, 3>> sizes;

	for (long long i = 0; i < coordinates.size(); i++)
	{
		for (long long j = i + 1; j < coordinates.size(); j++)
		{
			long long dx = llabs(coordinates[i].first - coordinates[j].first) + 1;
			long long dy = llabs(coordinates[i].second - coordinates[j].second) + 1;

			std::array<long long, 3> tmp = {i, j, dx * dy};
			sizes.push_back(tmp);
		}
	}

	std::sort(sizes.begin(), sizes.end(), comp);
	// reverse sorted array of all the biggest rectangles, now we work backwards to find the first rectangle that is inside the loop
	for (size_t i = 0; i < sizes.size(); i++)
	{
		// std::cout << sizes[i][2] << std::endl;
		if (in_polygon(coordinates, sizes[i][0], sizes[i][1]))
		{
			std::cout << sizes[i][2] << std::endl;
			break;
		}
	}

	return (0);
}