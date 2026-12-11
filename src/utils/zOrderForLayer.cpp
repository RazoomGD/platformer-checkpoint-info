#include "utils.hpp"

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
