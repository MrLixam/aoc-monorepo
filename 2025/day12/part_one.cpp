#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <array>

typedef std::array<std::array<bool, 3>, 3> ShapeRotation;

struct Shape
{
	std::array<ShapeRotation, 4> rotations;
	short area;
};

struct zone
{
	size_t length;
	size_t width;

	std::vector<int> shapes_required;
};

ShapeRotation rotate_shape(const ShapeRotation &shape)
{
	ShapeRotation new_shape{};
	for (int i = 0; i < 3; i++)
	{
		for (int j = 0; j < 3; j++)
		{
			new_shape[j][2 - i] = shape[i][j];
		}
	}
	return new_shape;
}

int main(int argc, char **argv)
{
	std::ifstream input_file("input", std::fstream::in);

	std::string line;

	std::vector<Shape> shapes;
	int shapes_parsed = 0;
	while (true)
	{
		if (shapes_parsed >= 6)
			break;
		getline(input_file, line);
		Shape shape{};
		for (int i = 0; i < 3; i++)
		{
			getline(input_file, line);
			for (int j = 0; j < 3; j++)
			{
				shape.rotations[0][i][j] = (line[j] == '#');
				if (shape.rotations[0][i][j])
					shape.area++;
			}
		}
		getline(input_file, line);
		shapes.push_back(shape);
		shapes_parsed++;
	}

	for (int i = 0; i < shapes.size(); i++)
		for (int r = 1; r < 4; r++)
			shapes[i].rotations[r] = rotate_shape(shapes[i].rotations[r - 1]);

	std::vector<zone> zones;
	while (getline(input_file, line))
	{
		std::stringstream is(line);
		std::string word;
		zone z;

		is >> word;
		std::stringstream dim_stream(word);
		size_t width, length;

		dim_stream >> width;
		dim_stream.ignore(1);
		dim_stream >> length;
		while (is >> word)
		{
			z.shapes_required.push_back(std::stoi(word));
		}
		z.width = width;
		z.length = length;
		zones.push_back(z);
	}

	for (size_t z = 0; z < zones.size(); z++)
	{
		size_t total = 0;
		for (int i = 0; i < zones[z].shapes_required.size(); i++)
			total += shapes[i].area * zones[z].shapes_required[i];
		if (total > zones[z].width * zones[z].length)
		{
			zones.erase(zones.begin() + z);
			z--;
		}
	}
	std::cout << "Part one: " << zones.size() << std::endl;
	// I fucking hate it, it was just the early heuristics that gave the answer

	return 0;
}

