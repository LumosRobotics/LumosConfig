#include "Settings.h"
#include <iostream>

int main() {
    std::cout << "=== Settings Module Test ===" << std::endl;
    
    Settings settings("TestApp");
    
    std::cout << "\n1. Testing setting values..." << std::endl;
    settings.setString("username", "john_doe");
    settings.setInt("max_connections", 100);
    settings.setDouble("timeout", 30.5);
    settings.setBool("debug_mode", true);
    settings.setString("server_url", "https://api.example.com");
    
    std::cout << "   - String: " << settings.getString("username") << std::endl;
    std::cout << "   - Int: " << settings.getInt("max_connections") << std::endl;
    std::cout << "   - Double: " << settings.getDouble("timeout") << std::endl;
    std::cout << "   - Bool: " << (settings.getBool("debug_mode") ? "true" : "false") << std::endl;
    std::cout << "   - URL: " << settings.getString("server_url") << std::endl;
    
    std::cout << "\n2. Testing save operation..." << std::endl;
    if (settings.save()) {
        std::cout << "   Settings saved successfully!" << std::endl;
    } else {
        std::cout << "   Failed to save settings!" << std::endl;
        return 1;
    }
    
    std::cout << "\n3. Testing load operation..." << std::endl;
    Settings loadedSettings("TestApp");
    if (loadedSettings.load()) {
        std::cout << "   Settings loaded successfully!" << std::endl;
        std::cout << "   Loaded username: " << loadedSettings.getString("username") << std::endl;
        std::cout << "   Loaded max_connections: " << loadedSettings.getInt("max_connections") << std::endl;
        std::cout << "   Loaded timeout: " << loadedSettings.getDouble("timeout") << std::endl;
        std::cout << "   Loaded debug_mode: " << (loadedSettings.getBool("debug_mode") ? "true" : "false") << std::endl;
        std::cout << "   Loaded server_url: " << loadedSettings.getString("server_url") << std::endl;
    } else {
        std::cout << "   Failed to load settings!" << std::endl;
        return 1;
    }
    
    std::cout << "\n4. Testing default values..." << std::endl;
    std::cout << "   Non-existent string (default 'N/A'): " << loadedSettings.getString("non_existent", "N/A") << std::endl;
    std::cout << "   Non-existent int (default 42): " << loadedSettings.getInt("non_existent", 42) << std::endl;
    std::cout << "   Non-existent double (default 3.14): " << loadedSettings.getDouble("non_existent", 3.14) << std::endl;
    std::cout << "   Non-existent bool (default false): " << (loadedSettings.getBool("non_existent", false) ? "true" : "false") << std::endl;
    
    std::cout << "\n5. Testing exists() method..." << std::endl;
    std::cout << "   'username' exists: " << (loadedSettings.exists("username") ? "true" : "false") << std::endl;
    std::cout << "   'non_existent' exists: " << (loadedSettings.exists("non_existent") ? "true" : "false") << std::endl;
    
    std::cout << "\n6. Testing remove() method..." << std::endl;
    loadedSettings.remove("debug_mode");
    std::cout << "   After removing 'debug_mode', exists: " << (loadedSettings.exists("debug_mode") ? "true" : "false") << std::endl;
    
    std::cout << "\n7. Testing persistence after modification..." << std::endl;
    loadedSettings.setString("new_setting", "test_value");
    if (loadedSettings.save()) {
        std::cout << "   Modified settings saved successfully!" << std::endl;
        
        Settings finalTest("TestApp");
        if (finalTest.load()) {
            std::cout << "   Final test - new_setting: " << finalTest.getString("new_setting") << std::endl;
            std::cout << "   Final test - debug_mode exists: " << (finalTest.exists("debug_mode") ? "true" : "false") << std::endl;
        }
    }
    
    std::cout << "\n=== All tests completed successfully! ===" << std::endl;
    return 0;
}