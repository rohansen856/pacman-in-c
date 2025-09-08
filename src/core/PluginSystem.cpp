#include "../../include/core/PluginSystem.hpp"
#include "../../include/core/GameState.hpp"
#include <algorithm>

PluginSystem& PluginSystem::getInstance() {
    static PluginSystem instance;
    return instance;
}

void PluginSystem::registerPlugin(std::unique_ptr<DebugPlugin> plugin) {
    std::string name = plugin->getName();
    pluginMap[name] = plugins.size();
    plugins.push_back(std::move(plugin));
    plugins.back()->initialize();
}

void PluginSystem::updatePlugins(const GameState& gameState) {
    for (auto& plugin : plugins) {
        if (plugin->isEnabled()) {
            plugin->update(gameState);
        }
    }
}

void PluginSystem::renderPlugins() {
    int yOffset = 0;
    for (auto& plugin : plugins) {
        if (plugin->isEnabled()) {
            plugin->render(0, yOffset, 80, 10);
            yOffset += 12;
        }
    }
}

void PluginSystem::enablePlugin(const std::string& name) {
    auto it = pluginMap.find(name);
    if (it != pluginMap.end()) {
        plugins[it->second]->setEnabled(true);
    }
}

void PluginSystem::disablePlugin(const std::string& name) {
    auto it = pluginMap.find(name);
    if (it != pluginMap.end()) {
        plugins[it->second]->setEnabled(false);
    }
}

void PluginSystem::togglePlugin(const std::string& name) {
    auto it = pluginMap.find(name);
    if (it != pluginMap.end()) {
        bool current = plugins[it->second]->isEnabled();
        plugins[it->second]->setEnabled(!current);
    }
}

std::vector<std::string> PluginSystem::getPluginNames() const {
    std::vector<std::string> names;
    for (const auto& pair : pluginMap) {
        names.push_back(pair.first);
    }
    return names;
}