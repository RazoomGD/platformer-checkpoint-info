#pragma once

#include "../mod.hpp"

// Playlayer

void Playlayer_createCheckpointLabelIfNotExists(CheckpointGameObject* cp, std::string_view str);
std::vector<CheckpointInfo> Playlayer_getCheckpointTimelineInfo();
int Playlayer_getCheckpointTotalCount();
int Playlayer_getCheckpointActivatedCount();
void Playlayer_setShouldRecordCheckpointFlag();

