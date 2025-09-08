#pragma once
#include <vector>
#include <memory>
#include <string>
#include <map>

class GameState;

class DebugPlugin {
public:
    virtual ~DebugPlugin() = default;
    virtual void initialize() {}
    virtual void update(const GameState& gameState) = 0;
    virtual void render(int x, int y, int width, int height) = 0;
    virtual std::string getName() const = 0;
    virtual bool isEnabled() const { return enabled; }
    virtual void setEnabled(bool state) { enabled = state; }

protected:
    bool enabled = true;
};

class PluginSystem {
public:
    static PluginSystem& getInstance();

    void registerPlugin(std::unique_ptr<DebugPlugin> plugin);
    void updatePlugins(const GameState& gameState);
    void renderPlugins();

    void enablePlugin(const std::string& name);
    void disablePlugin(const std::string& name);
    void togglePlugin(const std::string& name);

    std::vector<std::string> getPluginNames() const;

private:
    std::vector<std::unique_ptr<DebugPlugin>> plugins;
    std::map<std::string, size_t> pluginMap;
};