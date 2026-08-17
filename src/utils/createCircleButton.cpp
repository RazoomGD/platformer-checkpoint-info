#include "utils.hpp"

CCMenuItemSpriteExtra* createCircleButton(std::string_view label, CCObject* target, SEL_MenuHandler callback, float scale) {
    auto lbl = CCLabelBMFont::create(label.data(), "bigFont.fnt");
    auto checkpoint = CCSprite::createWithSpriteFrameName("checkpoint_01_001.png");
    checkpoint->addChildAtPosition(lbl, Anchor::Center, ccp(0, 1.5));
    auto circle = CircleButtonSprite::create(checkpoint, CircleBaseColor::Green, CircleBaseSize::MediumAlt);
    lbl->limitLabelWidth(circle->getContentWidth() * 0.8, 0.8, 0.1);
    circle->setScale(scale);
    return CCMenuItemSpriteExtra::create(circle, target, callback);
}
