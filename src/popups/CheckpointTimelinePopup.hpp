#pragma once

#include "../mod.hpp"
#include "../utils/utils.hpp"
#include <Geode/ui/GeodeUI.hpp>
#include "../hooks/PlayLayer.hpp"

class CheckpointTimelinePopup : public Popup {
private:
	ScrollableContentLayer* m_scrollLayer = nullptr;
	bool m_scrolling = false;

protected:

    bool init(const std::vector<CheckpointInfo>& history, int total) {
		const float popupWidth = CCDirector::get()->getWinSize().width - 40;
		const float popupHeight = 160.f;

        if (!Popup::init(popupWidth, popupHeight, "GJ_square01.png"))
            return false;

        // m_closeBtn->setVisible(false);
		setTitle("Checkpoint Timeline");
		m_title->setPositionY(m_title->getPositionY() + 1);

		auto buildRet = buildCheckpointTimeline(history, total);
		auto timeline = buildRet.m_timeline;
		auto scrollX = buildRet.m_currentCpTimelineX;
		auto currAttempt = 1;
		if (auto pl = PlayLayer::get()) {
			buildRet.m_deltaWithFailsTotal = pl->m_timePlayed;
			currAttempt = pl->m_attempts;
		}
		// m_mainLayer->addChildAtPosition(timeline, Anchor::Center);

		auto infoBtn = InfoAlertButton::create("Platformer Checkpoint Info", 
			"<cj>Clear Time:</c> time to pass the section without failed attempts\n"
			"<cy>Total Time:</c> total time to pass the section\n"
			"<cp>Attempts:</c> total attempts to pass the section\n"
			"(you can configure shown information in mod settings)",
			0.75
		);
		m_buttonMenu->addChildAtPosition(infoBtn, Anchor::TopRight, ccp(-18, -18));

		m_scrollLayer = ScrollableContentLayer::create({popupWidth - 30, 80});
		m_scrollLayer->m_horizontal = true;

		m_scrollLayer->setContentHeight(timeline->getContentWidth());
		m_scrollLayer->m_content->addChild(timeline);
		if (timeline->getContentWidth() < m_scrollLayer->getContentWidth()) {
			timeline->setPositionX((m_scrollLayer->getContentWidth() - timeline->getContentWidth()) / 2);
		}

		timeline->ignoreAnchorPointForPosition(true);

		m_mainLayer->addChildAtPosition(m_scrollLayer, Anchor::Center);

		m_scrollLayer->ignoreAnchorPointForPosition(false);
		m_scrollLayer->scrollTo(scrollX - m_scrollLayer->getContentWidth() * 0.7);
		m_scrollLayer->setZOrder(5);


		// auto border = ListBorders::create();
        // border->setSpriteFrames("GJ_commentTop_001.png", "GJ_commentSide_001.png");
        // m_scrollLayer->addChild(border, 3);
        // border->setContentSize(m_scrollLayer->getContentSize());
        // border->setPosition(m_scrollLayer->getContentSize() / 2);

		auto bg = NineSlice::create("GJ_square06.png");
		bg->setColor({104, 58, 35});
		m_mainLayer->addChild(bg, 1);
		bg->setContentSize(m_scrollLayer->getContentSize() + ccp(5, 10));
		bg->setPosition(m_scrollLayer->getPosition());

		auto bgBorder = NineSlice::create("GJ_square07.png");
		bgBorder->setColor({255, 170, 85});
		bgBorder->setOpacity(100);
		m_mainLayer->addChild(bgBorder, 2);
		bgBorder->setContentSize(bg->getContentSize());
		bgBorder->setPosition(m_scrollLayer->getPosition());

		const auto upperLabelType = ModSettings::getUpperRowType();
		const auto lowerLabelType = ModSettings::getLowerRowType();
		const auto getStrings = [upperLabelType, lowerLabelType] (double deltaWithFails, double deltaWithoutFails, int attempts) {
			std::pair<std::string, std::string> ret;
			if (upperLabelType == ModSettings::TimelineLabelType::ClearTime) ret.first = "Clear time: " + timeToString(deltaWithoutFails);
			if (upperLabelType == ModSettings::TimelineLabelType::TotalTime) ret.first = "Total time: " + timeToString(deltaWithFails);
			if (upperLabelType == ModSettings::TimelineLabelType::Attempts) ret.first = "Attempts: " + std::to_string(attempts);
			if (lowerLabelType == ModSettings::TimelineLabelType::ClearTime) ret.second = "Clear time: " + timeToString(deltaWithoutFails);
			if (lowerLabelType == ModSettings::TimelineLabelType::TotalTime) ret.second = "Total time: " + timeToString(deltaWithFails);
			if (lowerLabelType == ModSettings::TimelineLabelType::Attempts) ret.second = "Attempts: " + std::to_string(attempts);
			return ret;
		};

		auto strings = getStrings(buildRet.m_deltaWithFailsTotal, buildRet.m_deltaWithoutFailsTotal, currAttempt);

		const float scale = 0.65;

		auto forUpperRow = CCLabelBMFont::create(strings.first.data(), "bigFont.fnt");
		auto forLowerRow = CCLabelBMFont::create(strings.second.data(), "goldFont.fnt");
		forUpperRow->setScale(0.8 * scale);
		forLowerRow->setScale(scale);

		if (lowerLabelType == ModSettings::TimelineLabelType::Nothing) {
			forLowerRow->setVisible(false);
			forUpperRow->setAnchorPoint({0.5, 0});
			m_buttonMenu->addChildAtPosition(forUpperRow, Anchor::Bottom, ccp(0, 13));
		} else {
			forUpperRow->setAnchorPoint({1, 0});
			m_buttonMenu->addChildAtPosition(forUpperRow, Anchor::Bottom, ccp(-20, 13));
		}

		if (upperLabelType == ModSettings::TimelineLabelType::Nothing) {
			forUpperRow->setVisible(false);
			forLowerRow->setAnchorPoint({0.5, 0});
			m_buttonMenu->addChildAtPosition(forLowerRow, Anchor::Bottom, ccp(0, 13));
		} else {
			forLowerRow->setAnchorPoint({0, 0});
			m_buttonMenu->addChildAtPosition(forLowerRow, Anchor::Bottom, ccp(20, 13));
		}

		// close with space
		addEventListener(KeybindSettingPressedEventV3(Mod::get(), "close-popup-key"), [this](const Keybind& keybind, bool down, bool repeat, double timestamp) {
			onClose(nullptr);
			return ListenerResult::Stop;
		});

		// create visibility toggler
		auto eyeOffSpr = CCSprite::create("eyeOff.png"_spr);
		auto eyeOnSpr = CCSprite::create("eyeOn.png"_spr);
		eyeOffSpr->setScale(0.4);
		eyeOnSpr->setScale(0.4);
		eyeOffSpr->setOpacity(128);
		eyeOnSpr->setOpacity(128);
		auto visibilityToggler = CCMenuItemToggler::create(
			eyeOffSpr, eyeOnSpr, this,
			menu_selector(CheckpointTimelinePopup::switchVisibility)
		);
		m_buttonMenu->addChildAtPosition(visibilityToggler, Anchor::BottomRight, ccp(-20, 20));
		if (auto pl = MyPlayLayer::getMy()) {
			visibilityToggler->toggle(pl->showLabels());
		}

        return true;
    }

	void switchVisibility(CCObject* btn) {
		auto toggler = static_cast<CCMenuItemToggler*>(btn);
		if (auto pl = MyPlayLayer::getMy()) {
			pl->showLabels(!toggler->isOn());
			Notification::create(
				toggler->isOn() ? "Labels hidden" : "Labels visible", 
				NotificationIcon::Info, 0.8
			)->show();
		}
	}

public:
    static CheckpointTimelinePopup* create(const std::vector<CheckpointInfo>& history, int total) {
        auto ret = new CheckpointTimelinePopup();
        if (ret && ret->init(history, total)) {
            ret->autorelease();
            return ret; 
        }
        CC_SAFE_DELETE(ret);
        return nullptr;
    }

	virtual bool ccTouchBegan(CCTouch* touch, CCEvent* event) override {
		m_scrolling = false;
		if (m_scrollLayer) {
			auto point = m_mainLayer->convertToNodeSpace(touch->getLocation());
			if (m_scrollLayer->boundingBox().containsPoint(point)) {
				if (m_scrollLayer->handleTouchBegan(touch)) {
					m_scrolling = true;
					return true;
				}
			}
		}
		return Popup::ccTouchBegan(touch, event);
	}

    virtual void ccTouchMoved(CCTouch* touch, CCEvent* event) override {
		if (m_scrolling) m_scrollLayer->handleTouchMoved(touch);
		else Popup::ccTouchMoved(touch, event);
	}

    virtual void ccTouchEnded(CCTouch* touch, CCEvent* event) override {
		if (m_scrolling) m_scrollLayer->handleTouchEnded(touch);
		else Popup::ccTouchEnded(touch, event);
		m_scrolling = false;
	}

    virtual void ccTouchCancelled(CCTouch* touch, CCEvent* event) override {
		if (m_scrolling) m_scrollLayer->handleTouchCancelled(touch);
		else Popup::ccTouchCancelled(touch, event);
		m_scrolling = false;
	}

};

