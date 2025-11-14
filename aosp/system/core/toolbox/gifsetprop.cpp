#include <ctype.h>
#include <stdlib.h>
#include <sys/system_properties.h>

#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>

#include <android-base/properties.h>
#include <android-base/strings.h>

using android::base::SetProperty;
using android::base::StartsWith;
using android::base::Trim;


void SavePropertyToFile(const std::string& name, const std::string& value) {
    std::string prop_file;
    std::string save_name = name; 

    if (StartsWith(name, "prop.ro.")) {
        prop_file = "/data/property/ro_props.conf";
        save_name = name.substr(5);
    } else if (StartsWith(name, "sim.")) {
        prop_file = "/data/property/sim_props.conf";
    } else if (StartsWith(name, "net.wifi.")) {
        prop_file = "/data/property/wifi_props.conf";
    } else {
        return;
    }

    std::ifstream check_file(prop_file);
    if (!check_file.good()) {
        std::ofstream create_file(prop_file);
        if (!create_file.is_open()) {
            std::cerr << "Failed to create file: " << prop_file << std::endl;
            return;
        }
        create_file.close();
    }

    std::ifstream in_file(prop_file);
    std::vector<std::string> lines;
    std::string line;
    bool found = false;

    while (std::getline(in_file, line)) {
        size_t pos = line.find('=');
        if (pos != std::string::npos) {
            std::string key = line.substr(0, pos);
            if (key == save_name) {
                lines.push_back(save_name + "=" + value);
                found = true;
                continue;
            }
        }
        lines.push_back(line);
    }

    if (!found) {
        lines.push_back(save_name + "=" + value);
    }

    std::ofstream out_file(prop_file);
    for (const auto& l : lines) {
        out_file << l << "\n";
    }
}

bool ValidatePropertyName(const std::string& name) {
    if (name.front() == '.' || name.back() == '.') {
        std::cerr << "Property names must not start or end with a '.'" << std::endl;
        return false;
    }

    if (name.find("..") != std::string::npos) {
        std::cerr << "'..' is not allowed in a property name" << std::endl;
        return false;
    }

    for (const auto& c : name) {
        if (!isalnum(c) && !strchr(":@_.-", c)) {
            std::cerr << "Invalid character '" << c << "' in name '" << name << "'" << std::endl;
            return false;
        }
    }

    return true;
}

bool ValidatePropertyValue(const std::string& value) {
    if (value.size() >= PROP_VALUE_MAX && !StartsWith(value, "ro.")) {
        std::cerr << "Value '" << value << "' is too long, " << value.size()
                  << " bytes vs a max of " << PROP_VALUE_MAX << std::endl;
        return false;
    }

    if (mbstowcs(nullptr, value.data(), 0) == static_cast<std::size_t>(-1)) {
        std::cerr << "Value '" << value << "' is not a UTF8 encoded string" << std::endl;
        return false;
    }

    return true;
}

bool SetPropertiesFromFile(const std::string& file_path, bool update_file = false) {
    std::ifstream file(file_path);
    if (!file.is_open()) {
        std::cerr << "Failed to open file: " << file_path << std::endl;
        return false;
    }

    std::string line;
    while (std::getline(file, line)) {
        line = Trim(line);

        if (line.empty() || line.front() == '#') {
            continue;
        }

        size_t pos = line.find('=');
        if (pos == std::string::npos) {
            std::cerr << "Invalid line in file: " << line << std::endl;
            continue;
        }

        std::string name = Trim(line.substr(0, pos));
        std::string value = Trim(line.substr(pos + 1));
        	
        // 属性名处理逻辑
		    if (name.find("prop.ro") == 0) {
		        // 以prop.ro开头，改为persist.ro
		        name = "persist.ro" + name.substr(7); // "prop.ro"长度为7
		    } else if (name.find("prop.") == 0) {
		        // 以prop.开头但不是prop.ro
		        if (name.length() > 5 && name.substr(5, 3) != "ro.") {
		            // 取消prop.前缀
		            name = name.substr(5);
		        }
		    }

        if (!ValidatePropertyName(name) || !ValidatePropertyValue(value)) {
            continue;
        }

        if (!SetProperty(name, value)) {
            std::cerr << "Failed to set property '" << name << "' to '" << value
                      << "'.\nSee dmesg for error reason." << std::endl;
            continue;
        }

        if (update_file) {
            SavePropertyToFile(name, value);
        }
    }

    return true;
}

bool SetPropertiesFromArgs(const std::vector<std::string>& args) {
    for (const auto& arg : args) {
        size_t pos = arg.find('=');
        if (pos == std::string::npos) {
            std::cerr << "Invalid argument: " << arg << std::endl;
            continue;
        }

        std::string name = Trim(arg.substr(0, pos));
        std::string value = Trim(arg.substr(pos + 1));

        if (!ValidatePropertyName(name) || !ValidatePropertyValue(value)) {
            continue;
        }

        if (!SetProperty(name, value)) {
            std::cerr << "Failed to set property '" << name << "' to '" << value
                      << "'.\nSee dmesg for error reason." << std::endl;
            continue;
        }

        SavePropertyToFile(name, value);
    }

    return true;
}

extern "C" int gifsetprop_main(int argc, char** argv) {
    if (argc == 1) {
        std::vector<std::string> default_files = {
            "/data/property/sim_props.conf",
            "/data/property/wifi_props.conf"
        };

        for (const auto& file : default_files) {
            if (!SetPropertiesFromFile(file, false)) {
                std::cerr << "Failed to load properties from file: " << file << std::endl;
                return EXIT_FAILURE;
            }
        }

        return EXIT_SUCCESS;
    }

    std::vector<std::string> args;
    std::string file_path;

    for (int i = 1; i < argc; i++) {
        std::string arg = argv[i];
        if (arg == "-f") {
            if (i + 1 >= argc) {
                std::cerr << "Missing file path after -f" << std::endl;
                return EXIT_FAILURE;
            }
            file_path = argv[++i];
        } else if (arg == "-a") {
            if (i + 1 >= argc) {
                std::cerr << "Missing property data after -a" << std::endl;
                return EXIT_FAILURE;
            }
            args.push_back(argv[++i]);
        } else {
            std::cerr << "Unknown option: " << arg << std::endl;
            return EXIT_FAILURE;
        }
    }

    if (!file_path.empty() && !SetPropertiesFromFile(file_path, true)) {
        return EXIT_FAILURE;
    }

    if (!args.empty() && !SetPropertiesFromArgs(args)) {
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}