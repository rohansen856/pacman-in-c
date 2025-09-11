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
    int debugX = 34;  // Start after game area and separator
    int yOffset = 8;  // Start below debug header

    for (auto& plugin : plugins) {
        if (plugin->isEnabled()) {
            plugin->render(debugX, yOffset, 45, 8);
            yOffset += 8;  // Reduced spacing between plugins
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