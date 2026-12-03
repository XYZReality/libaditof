#ifndef ADSD3500_MEDIA_NODES_H
#define ADSD3500_MEDIA_NODES_H

#include <map>
#include <regex>
#include <string>
#include <utility>
#include <vector>

namespace aditof {

inline std::vector<std::pair<std::string, std::string>>
adsd3500MediaNodes(const std::string &dot) {
    std::map<std::string, std::string> videos, subdevs;
    const std::regex node("(vi-output, )?adsd3500 ([0-9]+-[0-9a-fA-F]+)\\\\n(/dev/(video|v4l-subdev)[0-9]+)");
    for (auto it = std::sregex_iterator(dot.begin(), dot.end(), node);
         it != std::sregex_iterator(); ++it) {
        const std::smatch &m = *it;
        if (m[1].matched && m[4] == "video")
            videos[m[2]] = m[3];
        else if (!m[1].matched && m[4] == "v4l-subdev")
            subdevs[m[2]] = m[3];
    }
    std::vector<std::pair<std::string, std::string>> nodes;
    for (const auto &video : videos) {
        auto subdev = subdevs.find(video.first);
        if (subdev != subdevs.end())
            nodes.emplace_back(video.second, subdev->second);
    }
    return nodes;
}

}

#endif
