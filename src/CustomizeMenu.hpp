#pragma once

#include <Geode/Geode.hpp>
#include "BongoCat.hpp"

using namespace geode::prelude;

class CustomizeMenu : public Popup {
public:
	static CustomizeMenu* create(BongoCat* cat);

	enum class Pages {
		Cats = 0,
		Hats = 1,
		Decos = 2,
		BGs = 3
	};

protected:
	bool init();
	ScrollLayer* createScroll(Pages page);

private:
	BongoCat* m_cat;
	Pages m_page = Pages::Cats;

	void rebuildScroll(Pages page);

	struct DesignData {
		std::vector<std::string> designs;
		std::string title;
	};

	std::vector<std::string> m_catDesigns {
		"Bongo",
		"Tabby",
		"Orange",
		"Gray",
		"Luna",
		"Fox",
		"Panda",
		"Tuxedo",
		"Sloth",
		"Space"
	};

	std::vector<std::string> m_hatDesigns {
		"None",
		"Party Hat",
		"Beanie",
		"Chef Hat",
		"Sombrero",
		"Top Hat",
		"Witch",
		"Crown",
		"Leaf",
		"Bongo",
		"Bread",
		"Strawberry",
		"UFO",
		"Orange",
		"Snowman",
		"Santa",
		"Cherry",
		"Player",
		"Monster",
		"Unicorn",
		"Antlers",
		"Horns"
	};

	std::vector<std::string> m_decoDesigns {
		"None",
		"Bowtie",
		"CAT",
		"Moustache",
		"Drink",
		"Bubble Gum",
		"Monocle",
		"Angry",
		"Tear",
		"Annoyed",
		"Name Plate",
		"Beak",
		"Happy"
	};
	
	std::vector<std::string> m_bgDesigns {
		"None",
		"Tree",
		"Sign",
		"Rainbow",
		"Lights"
	};


	std::vector<DesignData> m_designs = {
		{m_catDesigns, "Cats"}, 
		{m_hatDesigns, "Hats"}, 
		{m_decoDesigns, "Decos"},
		{m_bgDesigns, "Backgrounds"}
	};
};