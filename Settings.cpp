#include "Settings.h"
#include <fstream>
#include <sstream>
#include <iostream>

#ifdef _WIN32
    #include <windows.h>
    #include <shlobj.h>
#else
    #include <unistd.h>
    #include <sys/stat.h>
    #include <pwd.h>
#endif

Settings::Settings(const std::string& appName) : m_appName(appName) {
}

Settings::~Settings() {
}

bool Settings::load() {
    std::string filePath = getSettingsFilePath();
    std::ifstream file(filePath);
    
    if (!file.is_open()) {
        return false;
    }
    
    std::string line;
    std::string jsonContent;
    while (std::getline(file, line)) {
        jsonContent += line + "\n";
    }
    file.close();
    
    if (jsonContent.empty()) {
        return false;
    }
    
    m_settings.clear();
    
    size_t start = jsonContent.find('{');
    size_t end = jsonContent.rfind('}');
    if (start == std::string::npos || end == std::string::npos || start >= end) {
        return false;
    }
    
    std::string content = jsonContent.substr(start + 1, end - start - 1);
    std::istringstream ss(content);
    std::string pair;
    
    while (std::getline(ss, pair, ',')) {
        size_t colonPos = pair.find(':');
        if (colonPos == std::string::npos) continue;
        
        std::string key = pair.substr(0, colonPos);
        std::string value = pair.substr(colonPos + 1);
        
        key.erase(0, key.find_first_not_of(" \t\n\r\""));
        key.erase(key.find_last_not_of(" \t\n\r\"") + 1);
        
        value.erase(0, value.find_first_not_of(" \t\n\r\""));
        value.erase(value.find_last_not_of(" \t\n\r\"") + 1);
        
        if (!key.empty()) {
            m_settings[key] = value;
        }
    }
    
    return true;
}

bool Settings::save() {
    std::string filePath = getSettingsFilePath();
    std::string dirPath = getSettingsDirectory();
    
    if (!ensureDirectoryExists(dirPath)) {
        return false;
    }
    
    std::ofstream file(filePath);
    if (!file.is_open()) {
        return false;
    }
    
    file << "{\n";
    bool first = true;
    for (const auto& pair : m_settings) {
        if (!first) {
            file << ",\n";
        }
        file << "  \"" << pair.first << "\": \"" << pair.second << "\"";
        first = false;
    }
    file << "\n}\n";
    
    file.close();
    return true;
}

void Settings::setString(const std::string& key, const std::string& value) {
    m_settings[key] = value;
}

void Settings::setInt(const std::string& key, int value) {
    m_settings[key] = std::to_string(value);
}

void Settings::setDouble(const std::string& key, double value) {
    m_settings[key] = std::to_string(value);
}

void Settings::setBool(const std::string& key, bool value) {
    m_settings[key] = value ? "true" : "false";
}

std::string Settings::getString(const std::string& key, const std::string& defaultValue) const {
    auto it = m_settings.find(key);
    return (it != m_settings.end()) ? it->second : defaultValue;
}

int Settings::getInt(const std::string& key, int defaultValue) const {
    auto it = m_settings.find(key);
    if (it != m_settings.end()) {
        try {
            return std::stoi(it->second);
        } catch (...) {
            return defaultValue;
        }
    }
    return defaultValue;
}

double Settings::getDouble(const std::string& key, double defaultValue) const {
    auto it = m_settings.find(key);
    if (it != m_settings.end()) {
        try {
            return std::stod(it->second);
        } catch (...) {
            return defaultValue;
        }
    }
    return defaultValue;
}

bool Settings::getBool(const std::string& key, bool defaultValue) const {
    auto it = m_settings.find(key);
    if (it != m_settings.end()) {
        std::string value = it->second;
        return (value == "true" || value == "1");
    }
    return defaultValue;
}

void Settings::remove(const std::string& key) {
    m_settings.erase(key);
}

bool Settings::exists(const std::string& key) const {
    return m_settings.find(key) != m_settings.end();
}

void Settings::clear() {
    m_settings.clear();
}

std::string Settings::getSettingsFilePath() const {
    return getSettingsDirectory() + "/" + m_appName + "_settings.json";
}

std::string Settings::getSettingsDirectory() const {
#ifdef _WIN32
    char* appDataPath = nullptr;
    if (SHGetKnownFolderPath(FOLDERID_RoamingAppData, 0, nullptr, (PWSTR*)&appDataPath) == S_OK) {
        std::string path = appDataPath;
        CoTaskMemFree(appDataPath);
        return path + "\\" + m_appName;
    }
    return ".";
#else
    const char* homeDir = getenv("HOME");
    if (!homeDir) {
        struct passwd* pw = getpwuid(getuid());
        if (pw) {
            homeDir = pw->pw_dir;
        }
    }
    
    if (homeDir) {
        return std::string(homeDir) + "/." + m_appName;
    }
    return ".";
#endif
}

bool Settings::ensureDirectoryExists(const std::string& path) const {
#ifdef _WIN32
    return CreateDirectoryA(path.c_str(), nullptr) || GetLastError() == ERROR_ALREADY_EXISTS;
#else
    struct stat st;
    if (stat(path.c_str(), &st) == 0) {
        return S_ISDIR(st.st_mode);
    }
    return mkdir(path.c_str(), 0755) == 0;
#endif
}