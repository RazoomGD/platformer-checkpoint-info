#include "../mod.hpp"
#include <Geode/modify/CheckpointGameObject.hpp>
#include "calls.hpp"
#include "../utils/utils.hpp"

class $modify(MyCheckpointGameObject, CheckpointGameObject) {
	$override
	void triggerObject(GJBaseGameLayer* layer, int uniqueID, gd::vector<int> const* remapKeys) {

		CheckpointGameObject::triggerObject(layer, uniqueID, remapKeys);
		

		if (auto pl = PlayLayer::get(); pl && pl->m_isPlatformer) {

			Playlayer_setShouldRecordCheckpointFlag();

			std::string str;
			int activatedCount = Playlayer_getCheckpointActivatedCount() + 1;
			int totalCount = Playlayer_getCheckpointTotalCount();
			double time = pl->m_timePlayed;
			switch (ModSettings::getLabelType()) {
				case ModSettings::CheckpointLabelType::Index: {
					str = fmt::format("{}/{}", activatedCount, totalCount);
					break;
				}
				case ModSettings::CheckpointLabelType::Time: {
					str = timeToString(time);
					break;
				}
				case ModSettings::CheckpointLabelType::TimeAndIndex: {
					str = fmt::format("{}/{}\n{}", activatedCount, totalCount, timeToString(time));
					break;
				}
				case ModSettings::CheckpointLabelType::Nothing: {
					return;
				}
				default: break;
			}
			Playlayer_createCheckpointLabelIfNotExists(this, str);
		}
	}

};