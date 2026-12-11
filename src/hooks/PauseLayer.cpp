#include "../mod.hpp"
#include <Geode/modify/PauseLayer.hpp>
#include "../popups/CheckpointTimelinePopup.hpp"
#include "../utils/utils.hpp"
#include "PlayLayer.hpp"

class $modify(MyPauseLayer, PauseLayer) {
	
	$override
	void customSetup() {
		PauseLayer::customSetup();
		if (auto pl = MyPlayLayer::getMy(); pl && pl->m_isPlatformer) {
			if (auto menu = m_mainLayer->getChildByID("left-button-menu")) {
				int activatedCount = pl->getCheckpointActivatedCount();
				int totalCount = pl->getCheckpointTotalCount();
				auto str = fmt::format("{}/{}", activatedCount, totalCount);
				
				auto btn = createCircleButton(str, this, menu_selector(MyPauseLayer::onTimelineBtn), 0.54);
				btn->setID("timeline-button"_spr);
	
				menu->addChild(btn);
				menu->updateLayout();
			}
		}
	}

	void onTimelineBtn(CCObject*) {
		if (auto pl = MyPlayLayer::getMy()) {
			auto history = pl->getCheckpointTimelineInfo();
			int totalCount = pl->getCheckpointTotalCount();
			CheckpointTimelinePopup::create(history, totalCount)->show();
		}
	}
};