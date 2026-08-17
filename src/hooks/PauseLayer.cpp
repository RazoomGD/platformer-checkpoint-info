#include "../mod.hpp"
#include <Geode/modify/PauseLayer.hpp>
#include "calls.hpp"
#include "../popups/CheckpointTimelinePopup.hpp"
#include "../utils/utils.hpp"

class $modify(MyPauseLayer, PauseLayer) {
	
	$override
	void customSetup() {
		PauseLayer::customSetup();
		if (!PlayLayer::get() || !PlayLayer::get()->m_isPlatformer) return;
		if (auto menu = getChildByID("right-button-menu")) {
			int activatedCount = Playlayer_getCheckpointActivatedCount();
			int totalCount = Playlayer_getCheckpointTotalCount();
			auto str = fmt::format("{}/{}", activatedCount, totalCount);
			
			auto btn = createCircleButton(str, this, menu_selector(MyPauseLayer::onTimelineBtn), 0.6);
			btn->setID("timeline-button"_spr);

			menu->addChild(btn);
			menu->updateLayout();
		}
	}

	void onTimelineBtn(CCObject*) {
		if (PlayLayer::get()) {
			auto history = Playlayer_getCheckpointTimelineInfo();
			int totalCount = Playlayer_getCheckpointTotalCount();
			CheckpointTimelinePopup::create(history, totalCount)->show();
		}
	}
};