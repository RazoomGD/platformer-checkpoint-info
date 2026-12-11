#include "../mod.hpp"
#include <Geode/modify/EndLevelLayer.hpp>
#include "../popups/CheckpointTimelinePopup.hpp"
#include "../utils/utils.hpp"
#include "PlayLayer.hpp"

class $modify(MyEndLevelLayer, EndLevelLayer) {
    void customSetup() {
        EndLevelLayer::customSetup();
        if (auto pl = PlayLayer::get(); pl && pl->m_isPlatformer) {
            if (auto mainLayer = getChildByID("main-layer")) {
                if (auto menu = mainLayer->getChildByID("button-menu")) {
                    auto btn = createCircleButton("", this, menu_selector(MyEndLevelLayer::onTimelineBtn));
                    btn->setID("timeline-button"_spr);
                    menu->addChild(btn);
                    btn->setPosition(ccp(150, -90));
                }
            }
        }
    }

    void onTimelineBtn(CCObject*) {
        if (auto pl = MyPlayLayer::getMy()) {
            auto history = pl->getCheckpointTimelineInfo();
            auto totalCount = pl->getCheckpointTotalCount();
            CheckpointTimelinePopup::create(history, totalCount)->show();
        }
	}
};
