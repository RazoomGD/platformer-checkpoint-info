#include "utils.hpp"
#include <algorithm>


BuildCheckpointTimelineRet buildCheckpointTimeline(const std::vector<CheckpointInfo>& history, int total) {
    auto base = CCDrawNode::create();

	const float sidePadding = 50;
	const float step = 30;
	const float baseHeight = 80;
	const float upperRowTextScale = 0.6;
	const float lowerRowTextScale = 0.6;
	const float timelineRowTextScale = 0.4;
	const float upperRowTextY = 60;
	const float lowerRowTextY = 45;
	const float timelineTextY = 15;
	const float timelineY = 25;
	const float timelineCircleRadius = 4;
	const float timelineLineWidth = step * 2 - 20;
	const float timelineLineHeight = 1;
	const float checkpointSpriteScale = 1;
	const float checkpointSpriteY = 50;
	const ccColor4F timelineColor = ccc4FFromccc3B(ccc3(255, 255, 255));
	const float labelWidthLimit = 35;

	float pos = sidePadding;

	base->drawCircle(ccp(pos, timelineY), timelineCircleRadius, timelineColor, 0, ccc4f(0,0,0,0), 16);

	auto startLabel = CCLabelBMFont::create("start", "bigFont.fnt");
	base->addChild(startLabel);
	startLabel->setPosition(pos, timelineTextY);
	startLabel->setScale(timelineRowTextScale);

	pos += step;

	double prevFirstSavedAt = 0;
	double prevLastLoadedAt = 0;
	int prevAttempt = 1;
	int totalPoints = std::max(total, int(history.size())) + 1;
	for (int i = 0; i < history.size(); i++) {
		if (history[i].m_isEnd) {
			totalPoints = i + 1;
			break;
		}
	}

	std::vector<CCPoint> linePoints;
	double deltaWithFailsSum = 0;
	double deltaWithoutFailsSum = 0;
	float currCheckpointX = pos;

	const auto upperLabelType = ModSettings::getUpperRowType();
	const auto lowerLabelType = ModSettings::getLowerRowType();
	const auto getStrings = [upperLabelType, lowerLabelType] (double deltaWithFails, double deltaWithoutFails, int attempts) {
		std::pair<std::string, std::string> ret;
		if (upperLabelType == ModSettings::TimelineLabelType::ClearTime) ret.first = timeToString(deltaWithoutFails);
		if (upperLabelType == ModSettings::TimelineLabelType::TotalTime) ret.first = timeToString(deltaWithFails);
		if (upperLabelType == ModSettings::TimelineLabelType::Attempts) ret.first = fmt::format("{} att", attempts);
		if (lowerLabelType == ModSettings::TimelineLabelType::ClearTime) ret.second = timeToString(deltaWithoutFails);
		if (lowerLabelType == ModSettings::TimelineLabelType::TotalTime) ret.second = timeToString(deltaWithFails);
		if (lowerLabelType == ModSettings::TimelineLabelType::Attempts) ret.second = fmt::format("{} att", attempts);
		return ret;
	};

	for (int i = 0; i < totalPoints; i++) {
		bool isLast = i == totalPoints - 1;
		
		linePoints.emplace_back(pos - timelineLineWidth / 2, timelineY);
		linePoints.emplace_back(pos + timelineLineWidth / 2, timelineY);
		
		std::optional<CheckpointInfo> optInfo;
		if (i < history.size()) {
			optInfo = history[i];
		}

		if (optInfo.has_value()) {
			double deltaWithoutFails = optInfo->m_firstSavedAt - prevLastLoadedAt;
			double deltaWithFails = optInfo->m_firstSavedAt - prevFirstSavedAt;
			int deltaAttempts = optInfo->m_attempt - prevAttempt + 1;

			prevFirstSavedAt = optInfo->m_firstSavedAt;
			prevLastLoadedAt = optInfo->m_lastLoadedAt;
			prevAttempt = optInfo->m_attempt;

			auto strings = getStrings(deltaWithFails, deltaWithoutFails, deltaAttempts);

			auto upperLbl = CCLabelBMFont::create(strings.first.data(), "bigFont.fnt");
			base->addChild(upperLbl);
			upperLbl->setPosition(pos, upperRowTextY);
			upperLbl->limitLabelWidth(labelWidthLimit, upperRowTextScale, 0.1);
			
			auto lowerLbl = CCLabelBMFont::create(strings.second.data(), "goldFont.fnt");
			base->addChild(lowerLbl);
			lowerLbl->setPosition(pos, lowerRowTextY);
			lowerLbl->limitLabelWidth(labelWidthLimit, lowerRowTextScale, 0.1);
		
			const auto middleRowY = (upperRowTextY + lowerRowTextY) / 2;
			if (upperLabelType == ModSettings::TimelineLabelType::Nothing) {
				upperLbl->setVisible(false);
				lowerLbl->setPosition(pos, middleRowY);
			}
			if (lowerLabelType == ModSettings::TimelineLabelType::Nothing) {
				lowerLbl->setVisible(false);
				upperLbl->setPosition(pos, middleRowY);
			}
			// if (deltaWithFails == deltaWithoutFails) {
			// 	lowerLbl->setVisible(false);
			// 	upperLbl->setPosition(pos, middleRowY);
			// }

			deltaWithoutFailsSum += deltaWithoutFails;
			deltaWithFailsSum += deltaWithFails;
		}

		pos += step;

		base->drawCircle(ccp(pos, timelineY), timelineCircleRadius, timelineColor, 0, ccc4f(0,0,0,0), 16);

		if (optInfo.has_value()) {
			currCheckpointX = pos;
		}

		if (!isLast) {
			auto checkpointSprite = CCSprite::create(optInfo.has_value() ? "green_checkpoint.png"_spr : "grey_checkpoint.png"_spr);
			base->addChild(checkpointSprite);
			checkpointSprite->setScale(checkpointSpriteScale);
			checkpointSprite->setPosition({pos, checkpointSpriteY});
		}

		std::string txt = isLast ? "end" : fmt::format("{}/{}", i + 1, total);

		auto timelineLabel = CCLabelBMFont::create(txt.data(), "bigFont.fnt");
		base->addChild(timelineLabel);
		timelineLabel->setPosition(pos, timelineTextY);
		timelineLabel->limitLabelWidth(step * 2 * 0.9, timelineRowTextScale, 0.1);

		pos += step;
	}

	base->drawLines(linePoints.data(), linePoints.size(), timelineLineHeight, timelineColor);

	base->setContentSize({pos - step + sidePadding, baseHeight});
	base->setAnchorPoint(ccp(.5f, .5f));

    return BuildCheckpointTimelineRet {
		.m_timeline = base,
		.m_deltaWithoutFailsTotal = deltaWithoutFailsSum,
		.m_deltaWithFailsTotal = deltaWithFailsSum,
		.m_currentCpTimelineX = currCheckpointX,
	};
}
