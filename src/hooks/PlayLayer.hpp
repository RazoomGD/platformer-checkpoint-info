#pragma once

#include "../mod.hpp"
#include <Geode/modify/PlayLayer.hpp>


class $modify(MyPlayLayer, PlayLayer) {
    struct Fields {
        CCArrayExt<CheckpointGameObject> m_checkpoints;
		// note: this is CheckpointGameObject uid, and NOT CheckpointObject uid
        std::unordered_map<int, CheckpointInfo> m_checkpointsInfo;
		std::vector<CCNodeContainer*> m_createdNodeContainers;
		Ref<CheckpointGameObject> m_willRecordThisCheckpoint;
		bool m_showLabels = true;
    };

	static MyPlayLayer* getMy();

	$override
	void createObjectsFromSetupFinished();

	$override
	void loadPersistentCheckpoint(std::string& save);

	$override
    CheckpointObject* createCheckpoint();
	
	$override
    void loadFromCheckpoint(CheckpointObject* object);
	
	$override
	void levelComplete();

	$override
	void resumeAndRestart(bool fromStart);

	$override
	void fullReset();

	$override
	void resetLevelFromStart();



	void recordThisCheckpoint(CheckpointGameObject* obj);

	void resetCheckpointLabels();

	void createCheckpointLabelIfNotExists(CheckpointGameObject* obj);

	std::vector<CheckpointInfo> getCheckpointTimelineInfo() ;

	int getCheckpointTotalCount();

	int getCheckpointActivatedCount();

	void showLabels(bool show);

	bool showLabels();

};

