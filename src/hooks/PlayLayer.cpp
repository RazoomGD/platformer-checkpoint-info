#include "../mod.hpp"
#include "calls.hpp"
#include "../popups/CheckpointTimelinePopup.hpp"
#include <Geode/modify/PlayLayer.hpp>
#include "../utils/utils.hpp"


class $modify(MyPlayLayer, PlayLayer) {
    struct Fields {
        int m_totalCheckpoints;
        std::unordered_map<int, CheckpointInfo> m_checkpoints;
		std::vector<CCNode*> m_createdNodes;
		bool m_shouldRecordCheckpoint = false;
    };

	$override
	void createObjectsFromSetupFinished() {
		PlayLayer::createObjectsFromSetupFinished();
		int count = 0;
		for (int i = 0; i < m_objects->count(); i++) {
			auto obj = static_cast<GameObject*>(m_objects->objectAtIndex(i));
			if (obj->m_objectID == 2063) count++;
		}
		m_fields->m_totalCheckpoints = count;
	}


	$override
    CheckpointObject* createCheckpoint() {
        auto ret = PlayLayer::createCheckpoint();
		auto f = m_fields.self();
        if (m_isPlatformer && f->m_shouldRecordCheckpoint) {
			f->m_shouldRecordCheckpoint = false;
			if (auto userObj = static_cast<CCInteger*>(ret->getUserObject(CHECKPOINT_USER_OBJ_ID))) {
				if (auto it = f->m_checkpoints.find(userObj->getValue()); it != f->m_checkpoints.end()) {
					it->second.nextSave(m_timePlayed);
					return ret;
				}
			}
			auto info = CheckpointInfo(m_timePlayed, m_attempts);
			f->m_checkpoints.insert({info.getUniqueId(), info});
			ret->setUserObject(CHECKPOINT_USER_OBJ_ID, CCInteger::create(info.getUniqueId()));
        }
        return ret;
    }

	void setShouldRecordCheckpointFlag() {
		m_fields->m_shouldRecordCheckpoint = true;
		queueInMainThread([this]{m_fields->m_shouldRecordCheckpoint = false;});
	}

	$override
    void loadFromCheckpoint(CheckpointObject* object) {
        PlayLayer::loadFromCheckpoint(object);
        if (m_isPlatformer) {
			auto f = m_fields.self();
			if (auto userObj = static_cast<CCInteger*>(object->getUserObject(CHECKPOINT_USER_OBJ_ID))) {
				if (auto it = f->m_checkpoints.find(userObj->getValue()); it != f->m_checkpoints.end()) {
					it->second.nextLoad(m_timePlayed);
				}
			}
        }
    }

	$override
	void levelComplete() {
		PlayLayer::levelComplete();
		if (m_isPlatformer) {
			auto f = m_fields.self();
			auto info = CheckpointInfo(m_timePlayed, m_attempts, true);
			f->m_checkpoints.insert({info.getUniqueId(), info});
        }
	}

	inline void resetCheckpointLabels() {
		m_fields->m_checkpoints.clear();
		for (auto &node : m_fields->m_createdNodes) {
			node->removeAllChildren();
		}
	}

	$override
	void resumeAndRestart(bool fromStart) {
		if (m_isPlatformer && fromStart) resetCheckpointLabels();
		PlayLayer::resumeAndRestart(fromStart);
	}

	$override
	void fullReset() {
		if (m_isPlatformer) resetCheckpointLabels();
		PlayLayer::fullReset();
	}

	$override
	void resetLevelFromStart() {
		if (m_isPlatformer) resetCheckpointLabels();
		PlayLayer::resetLevelFromStart();
	}

	std::vector<CheckpointInfo> getCheckpointTimelineInfo() {
		std::vector<CheckpointInfo> ret;
		for (const auto& [key, val] : m_fields->m_checkpoints) {
			ret.push_back(val);
		}
		std::sort(ret.begin(), ret.end(), [](auto &a, auto &b){return a.m_order < b.m_order;});
		return ret;
	}

	// void updateProgressbar() {
	// 	PlayLayer::updateProgressbar();
	// 	log::info("{} -- {}", m_timePlayed, m_attemptTime);
	// }

	int getCheckpointTotalCount() {
		return m_fields->m_totalCheckpoints;
	}

	int getCheckpointActivatedCount() {
		return m_fields->m_checkpoints.size();
	}

	int zOrderForLayer(GameObject* obj) {
		auto z = obj->m_zLayer == ZLayer::Default ? obj->m_defaultZLayer : obj->m_zLayer;
		switch (z) {
			case ZLayer::B5: return -1360;
			case ZLayer::B4: return -1060;
			case ZLayer::B3: return -760;
			case ZLayer::B2: return -460;
			case ZLayer::B1: return -160;
			case ZLayer::T1: return 220;
			case ZLayer::T2: return 520;
			case ZLayer::T3: return 820;
			case ZLayer::T4: return 1160;
			default: return 1160;
		}
	}

	void createCheckpointLabelIfNotExists(CheckpointGameObject* cp, std::string_view str) {
		int zOrder = zOrderForLayer(cp);
		auto nodeContainerId = fmt::format("labels-{}"_spr, zOrder);
		auto nodeContainer = m_objectLayer->getChildByID(nodeContainerId);
		if (!nodeContainer) {
			nodeContainer = CCNodeContainer::create();
			nodeContainer->setID(nodeContainerId);
			m_objectLayer->addChild(nodeContainer);
			nodeContainer->setZOrder(zOrder + 1);
			m_fields->m_createdNodes.push_back(nodeContainer);
		}
		if (!nodeContainer->getChildByTag(cp->m_uniqueID)) {
			auto levelFont = getFontFileById(m_levelSettings->m_fontIndex + 1);
			auto label = CCLabelBMFont::create(str.data(), levelFont.data());
			label->setScale(0.45);
			nodeContainer->addChild(label);
			label->setPosition(cp->getPosition());
			label->setTag(cp->m_uniqueID);
		}
	}
};


// cross-calls

void Playlayer_createCheckpointLabelIfNotExists(CheckpointGameObject* cp, std::string_view str) {
	if (auto pl = modify_cast<MyPlayLayer*>(PlayLayer::get()))
		pl->createCheckpointLabelIfNotExists(cp, str);
}


std::vector<CheckpointInfo> Playlayer_getCheckpointTimelineInfo() {
	if (auto pl = modify_cast<MyPlayLayer*>(PlayLayer::get()))
		return pl->getCheckpointTimelineInfo();
	return {};
}

int Playlayer_getCheckpointTotalCount() {
	if (auto pl = modify_cast<MyPlayLayer*>(PlayLayer::get()))
		return pl->getCheckpointTotalCount();
	return 0;
}

int Playlayer_getCheckpointActivatedCount() {
	if (auto pl = modify_cast<MyPlayLayer*>(PlayLayer::get()))
		return pl->getCheckpointActivatedCount();
	return 0;
}

void Playlayer_setShouldRecordCheckpointFlag() {
	if (auto pl = modify_cast<MyPlayLayer*>(PlayLayer::get()))
		pl->setShouldRecordCheckpointFlag();
}