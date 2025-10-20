#pragma once

#include <string>
#include <unordered_map>
#include <memory>

class Settings {
public:
    Settings(const std::string& appName);
    ~Settings();

    bool load();
    bool save();
    
    void setString(const std::string& key, const std::string& value);
    void setInt(const std::string& key, int value);
    void setDouble(const std::string& key, double value);
    void setBool(const std::string& key, bool value);
    
    std::string getString(const std::string& key, const std::string& defaultValue = "") const;
    int getInt(const std::string& key, int defaultValue = 0) const;
    double getDouble(const std::string& key, double defaultValue = 0.0) const;
    bool getBool(const std::string& key, bool defaultValue = false) const;
    
    void remove(const std::string& key);
    bool exists(const std::string& key) const;
    void clear();

private:
    std::string getSettingsFilePath() const;
    std::string getSettingsDirectory() const;
    bool ensureDirectoryExists(const std::string& path) const;

    std::string m_appName;
    std::unordered_map<std::string, std::string> m_settings;
};