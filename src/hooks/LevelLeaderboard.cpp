// #include "../mod.hpp"
// #include <Geode/modify/LevelLeaderboard.hpp>

// class $modify(MyLevelLeaderboard, LevelLeaderboard) {

//     $override
//     bool init(GJGameLevel* level, LevelLeaderboardType type, LevelLeaderboardMode mode) {
//         if (!LevelLeaderboard::init(level, type, mode)) return false;

// 		if (auto menu = m_mainLayer->getChildByID("mode-menu")) {
// 			auto btn = createCircleButton("", this, menu_selector(MyPauseLayer::onTimelineBtn), 0.6);
// 			btn->setID("timeline-button"_spr);
// 			menu->addChild(btn);
// 			menu->updateLayout();
// 		}
//         return true;
//     }

// 	void onTimelineBtn(CCObject*) {
// 		if (PlayLayer::get()) {
			
// 			CheckpointTimelinePopup::create(history, totalCount)->show();
// 		}
// 	}
// };

// todo: implement saving level progresses in the future
