#pragma once

class SearchBehavior {
public:
    std::string searchValue{};

    bool matches(const std::string& value) const {
        if (searchValue.empty()) return true;

        auto it = std::search(
            value.begin(), value.end(),
            searchValue.begin(), searchValue.end(),
            [](unsigned char a, unsigned char b) {
                return std::tolower(a) == std::tolower(b);
            }
        );

        return it != value.end();
    }
};
