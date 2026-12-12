#include "MapData.h"
#include "Game.h"
#include "MainMenu.h"
#include "TextureLoader.h"
#include "StringUtils.h"
#include "Enemy.h"
#include "tinyxml2.h"
#include <stdexcept>

namespace myGame {
	MapData::MapData(const Data& data) : data{ data }, winZone(0, 0, 0, 0), loaded(false) {}
	void MapData::loadLevel(const int lvl)
	{
		string path = data.maps.place + std::to_string(lvl) + ".tmx";
		tinyxml2::XMLDocument doc;
		if (doc.LoadFile(path.c_str()) != tinyxml2::XML_SUCCESS) {
			throw std::runtime_error("Failed read width/height data");
		}

		tinyxml2::XMLElement* map = doc.FirstChildElement("map");
		if (!map || map->QueryIntAttribute("width", &width) != tinyxml2::XML_SUCCESS ||
			map->QueryIntAttribute("height", &height) != tinyxml2::XML_SUCCESS ||
			width <= 0 || height <= 0) {
			throw std::runtime_error("Invalid map dimensions: " + path);
		}

		enemies.clear();
		walls.clear();

		// load tiles
		auto layer = map->FirstChildElement("layer");
		auto tileData = layer ? layer->FirstChildElement("data") : nullptr;
		const char* csv = tileData ? tileData->GetText() : nullptr;
		if (!csv) {
			throw std::runtime_error("Missing tile data: " + path);
		}
		vector<string> lines;
		split(trim(csv), lines, '\n');
		if (lines.size() != static_cast<size_t>(height)) {
			throw std::runtime_error("Invalid tile row count: " + path);
		}
		vector<string> buf;
		tileNums.assign(height, std::vector<int>(width));
		for (size_t i = 0; i < height; i++) {
			split(lines[i], buf, ',');
			if (buf.size() < static_cast<size_t>(width)) {
				throw std::runtime_error("Too few tiles in row " + std::to_string(i + 1) + ": " + path);
			}
			for (int j = 0; j < width; j++) {
				tileNums[i][j] = stoi(buf[j]) - 1;
			}
		}
#ifdef DEBUG
		for (size_t i = 0; i < height; i++)
		{
			for (size_t j = 0; j < width; j++)
			{
				printf("%2d, ", tileNums[i][j]);
			}
			printf("\n");
		}
#endif // DEBUG

		// load objects
		auto objectgroup = map->FirstChildElement("objectgroup");
		tinyxml2::XMLElement* element = objectgroup->FirstChildElement("object");
		while (element != NULL) {
			int x = 0, y = 0;
			string type = element->Attribute("type");
			if (type.empty()) continue;

			if (element->QueryIntAttribute("x", &x) == tinyxml2::XML_NO_ATTRIBUTE) continue;
			if (element->QueryIntAttribute("y", &y) == tinyxml2::XML_NO_ATTRIBUTE) continue;

			if (type == "rect") {
				int w = 0, h = 0;
				if (element->QueryIntAttribute("width", &w) == tinyxml2::XML_NO_ATTRIBUTE) continue;
				if (element->QueryIntAttribute("height", &h) == tinyxml2::XML_NO_ATTRIBUTE) continue;

				walls.push_back(std::make_unique<Rectangle>(x, y, w, h));
			}
			else if (type == "triangle")
			{
				string name = element->Attribute("name");
				if (name == "right")
					walls.push_back(std::make_unique<RightTriangle>(x, y - RightTriangle::SIDE));
				else
					walls.push_back(std::make_unique<LeftTriangle>(x, y));

			}
			else if (type == "playerSpawn")
			{
				player = { x, y };
			}
			else if (type == "enemy") {
				enemies.push_back({ x, y });
			}
			else if (type == "win") {
				int w = 0, h = 0;
				if (element->QueryIntAttribute("width", &w) == tinyxml2::XML_NO_ATTRIBUTE) continue;
				if (element->QueryIntAttribute("height", &h) == tinyxml2::XML_NO_ATTRIBUTE) continue;

				winZone = Rectangle(x, y, w, h);
			}
			element = element->NextSiblingElement("object");
		}
		loaded = true;
	}

	size_t MapData::enemyCount() { return enemies.size(); }
}
