#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/modify/CCHttpClient.hpp>

using namespace geode::prelude;

//https://kotgdps1hn.ps.fhgdps.com
const std::string GDPS_HOST = "https://kotgdps1hn.ps.fhgdps.com";

class $modify(CustomHttpHook, CCHttpClient) {
    void send(CCHttpRequest* req) {
        std::string link = req->getUrl();
        std::string origHttpsWww = "https://www.boomlings.com";
        std::string origHttpWww = "http://www.boomlings.com";
        std::string origHttps = "https://boomlings.com";
        std::string origHttp = "http://boomlings.com";

        if (auto idx = link.find(origHttpsWww); idx != std::string::npos) {
            link.replace(idx, origHttpsWww.size(), GDPS_HOST);
            req->setUrl(link.c_str());
        } else if (auto idx = link.find(origHttpWww); idx != std::string::npos) {
            link.replace(idx, origHttpWww.size(), GDPS_HOST);
            req->setUrl(link.c_str());
        } else if (auto idx = link.find(origHttps); idx != std::string::npos) {
            link.replace(idx, origHttps.size(), GDPS_HOST);
            req->setUrl(link.c_str());
        } else if (auto idx = link.find(origHttp); idx != std::string::npos) {
            link.replace(idx, origHttp.size(), GDPS_HOST);
            req->setUrl(link.c_str());
        }

        CCHttpClient::send(req);
    }
};

class $modify(CustomMenuHook, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;

        if (auto oldTitle = this->getChildByID("main-title")) {
            if (auto newTitle = CCSprite::create("logo.png"_spr)) {
                newTitle->setPosition(oldTitle->getPosition());
                newTitle->setScale(0.8f);
                oldTitle->setVisible(false);
                this->addChild(newTitle);
            }
        }

        return true;
    }
};
