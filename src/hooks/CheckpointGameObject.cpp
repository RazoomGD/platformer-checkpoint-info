#include "../mod.hpp"
#include <Geode/modify/CheckpointGameObject.hpp>
#include "PlayLayer.hpp"

class $modify(MyCheckpointGameObject, CheckpointGameObject) {
	$override
	void triggerObject(GJBaseGameLayer* layer, int uniqueID, std::vector<int> const* remapKeys) {
		CheckpointGameObject::triggerObject(layer, uniqueID, remapKeys);
		if (auto pl = MyPlayLayer::getMy(); pl && pl->m_isPlatformer) {
			pl->recordThisCheckpoint(this);
		}
	}
};

