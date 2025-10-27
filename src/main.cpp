#include <Geode/Geode.hpp>
#include <ctime>
#include <Geode/binding/GJGameLevel.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;
$on_mod(Loaded) {
	srand(time(0));
}

std::string stringGen() {
	int radNum = rand() % 5;
	std::string gennedString = "";
	for (int i = -1; i <= radNum; i++) {
		if (Mod::get()->getSettingValue<bool>("no")) 
			gennedString += "#";
		else
			gennedString += static_cast<char>(rand() % 95);
	}
	if (Mod::get()->getSettingValue<bool>("no"))
		return gennedString;
	return gennedString + std::string("%").c_str();
}

class $modify(PlayLayer) {
    void updateProgressbar() {
        PlayLayer::updateProgressbar();
        if (!(Mod::get()->getSettingValue<bool>("disabled"))) {
            int currentPercent = (int)this->getCurrentPercent();
			if (Mod::get()->getSettingValue<bool>("only cursed numbers")) {
				if (currentPercent == 67|| currentPercent == 41 || currentPercent == 61) {
						std::string persant = stringGen();
					m_percentageLabel->setString(persant.c_str());
					currentPercent = (int)this->getCurrentPercent();
				}
			}
			else {
				std::string persant = stringGen();
				m_percentageLabel->setString(persant.c_str());
				currentPercent = (int)this->getCurrentPercent();
			}
    	}
	}
};
