#include "PlayLayer.hpp"

#include "../popups/CheckpointTimelinePopup.hpp"
#include "../utils/utils.hpp"

MyPlayLayer* MyPlayLayer::getMy() {
	if (auto pl = PlayLayer::get()) return modify_cast<MyPlayLayer*>(pl);
	return nullptr;
}


void MyPlayLayer::createObjectsFromSetupFinished() {
	PlayLayer::createObjectsFromSetupFinished();
	auto f = m_fields.self();
	for (int i = 0; i < m_objects->count(); i++) {
		auto obj = static_cast<GameObject*>(m_objects->objectAtIndex(i));
		if (obj->m_objectID == 2063) {
			f->m_checkpoints.push_back(static_cast<CheckpointGameObject*>(obj));
		}
	}
}

void MyPlayLayer::loadPersistentCheckpoint(std::string& save) {
	PlayLayer::loadPersistentCheckpoint(save);
	// auto str = ZipUtils::decompressString(save, 0, 11);
	// auto cp = CheckpointObject::create();
	// deserializeCheckpoint(cp, str, this);
	
	// restore previously triggered checkpoints
	for (auto cp : m_fields->m_checkpoints) {
		if (m_effectManager->hasBeenTriggered(cp->m_uniqueID, m_player1->m_uniqueID) || m_effectManager->hasBeenTriggered(cp->m_uniqueID, m_player2->m_uniqueID)) {
			auto info = CheckpointInfo(m_timePlayed, m_attempts);
			m_fields->m_checkpointsInfo.insert({cp->m_uniqueID, info});
			// dont add labels, because they can be incorrect
			// createCheckpointLabelIfNotExists(cp);
		}
	}
}



void MyPlayLayer::createCheckpointLabelIfNotExists(CheckpointGameObject* obj) {
	// get node container for z-order
	int zOrder = zOrderForLayer(obj);
	auto nodeContainerId = fmt::format("labels-{}"_spr, zOrder);
	auto nodeContainer = static_cast<CCNodeContainer*>(m_objectLayer->getChildByID(nodeContainerId));
	if (!nodeContainer) {
		nodeContainer = CCNodeContainer::create();
		nodeContainer->setID(nodeContainerId);
		m_objectLayer->addChild(nodeContainer);
		nodeContainer->setZOrder(zOrder + 1);
		m_fields->m_createdNodeContainers.push_back(nodeContainer);
		nodeContainer->setVisible(m_fields->m_showLabels);
	}
	// determine the string
	std::string str;
	int activatedCount = getCheckpointActivatedCount();
	int totalCount = getCheckpointTotalCount();
	switch (ModSettings::getLabelType()) {
		case ModSettings::CheckpointLabelType::Index: {
			str = fmt::format("{}/{}", activatedCount, totalCount);
			break;
		}
		case ModSettings::CheckpointLabelType::Time: {
			str = timeToString(m_timePlayed);
			break;
		}
		case ModSettings::CheckpointLabelType::TimeAndIndex: {
			str = fmt::format("{}/{}\n{}", activatedCount, totalCount, timeToString(m_timePlayed));
			break;
		}
		case ModSettings::CheckpointLabelType::Nothing: break;
		default: break;
	}
	// add or update label
	if (auto existingLabel = static_cast<Label*>(nodeContainer->getChildByTag(obj->m_uniqueID))) {
		existingLabel->setVisible(true);
		existingLabel->setOpacity(255);
		existingLabel->setText(str);
	} else {
		auto levelFont = getFontFileById(m_levelSettings->m_fontIndex);
		auto label = Label::create(str, levelFont);
		label->setScale(0.45);
		nodeContainer->addChild(label);
		label->setPosition(obj->getPosition());
		label->setTag(obj->m_uniqueID);
	}
}



CheckpointObject* MyPlayLayer::createCheckpoint() {
	auto ret = PlayLayer::createCheckpoint();

	auto f = m_fields.self();
	if (m_isPlatformer && f->m_willRecordThisCheckpoint) {

		auto uid = f->m_willRecordThisCheckpoint->m_uniqueID;

		if (auto it = f->m_checkpointsInfo.find(uid); it != f->m_checkpointsInfo.end()) {
			it->second.nextSave(m_timePlayed);
		} else {
			auto info = CheckpointInfo(m_timePlayed, m_attempts);
			f->m_checkpointsInfo.insert({uid, info});
			ret->setUserObject(CHECKPOINT_OBJECT_USER_OBJ_ID, CCInteger::create(uid));
		}
		
		createCheckpointLabelIfNotExists(f->m_willRecordThisCheckpoint);
		
		f->m_willRecordThisCheckpoint = nullptr;
	}
	return ret;
}


void MyPlayLayer::recordThisCheckpoint(CheckpointGameObject* obj) {
	m_fields->m_willRecordThisCheckpoint = obj;
	queueInMainThread([this]{m_fields->m_willRecordThisCheckpoint = nullptr;});
}

void MyPlayLayer::loadFromCheckpoint(CheckpointObject* object) {
	PlayLayer::loadFromCheckpoint(object);
	if (m_isPlatformer) {
		auto f = m_fields.self();
		if (auto userObj = static_cast<CCInteger*>(object->getUserObject(CHECKPOINT_OBJECT_USER_OBJ_ID))) {
			if (auto it = f->m_checkpointsInfo.find(userObj->getValue()); it != f->m_checkpointsInfo.end()) {
				it->second.nextLoad(m_timePlayed);
			}
		}
	}
}

void MyPlayLayer::levelComplete() {
	PlayLayer::levelComplete();
	if (m_isPlatformer) {
		auto f = m_fields.self();
		auto info = CheckpointInfo(m_timePlayed, m_attempts, true);
		f->m_checkpointsInfo.insert({9999999, info});
	}
}

void MyPlayLayer::resetCheckpointLabels() {
	m_fields->m_checkpointsInfo.clear();
	for (auto node : m_fields->m_createdNodeContainers) {
		for (auto ch : node->getChildrenExt()) {
			ch->setVisible(false);
		}
	}
}

void MyPlayLayer::resumeAndRestart(bool fromStart) {
	if (m_isPlatformer && fromStart) resetCheckpointLabels();
	PlayLayer::resumeAndRestart(fromStart);
}

void MyPlayLayer::fullReset() {
	if (m_isPlatformer) resetCheckpointLabels();
	PlayLayer::fullReset();
}

void MyPlayLayer::resetLevelFromStart() {
	if (m_isPlatformer) resetCheckpointLabels();
	PlayLayer::resetLevelFromStart();
}

std::vector<CheckpointInfo> MyPlayLayer::getCheckpointTimelineInfo() {
	std::vector<CheckpointInfo> ret;
	for (const auto& [key, val] : m_fields->m_checkpointsInfo) {
		ret.push_back(val);
	}
	std::sort(ret.begin(), ret.end(), [](auto &a, auto &b){return a.m_lastLoadedAt < b.m_lastLoadedAt;});
	return ret;
}



int MyPlayLayer::getCheckpointTotalCount() {
	return m_fields->m_checkpoints.size();
}

int MyPlayLayer::getCheckpointActivatedCount() {
	return m_fields->m_checkpointsInfo.size();
}

void MyPlayLayer::showLabels(bool show) {
	m_fields->m_showLabels = show;
	for (auto el : m_fields->m_createdNodeContainers) {
		el->setVisible(show);
	}
}

bool MyPlayLayer::showLabels() {
	return m_fields->m_showLabels;
}




