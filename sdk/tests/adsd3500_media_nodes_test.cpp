#include "adsd3500_media_nodes.h"

#include <gtest/gtest.h>

using aditof::adsd3500MediaNodes;

namespace {
const char *kBoot = R"(	n00000016 [label="{{} | adsd3500 2-0038\n/dev/v4l-subdev7 | {<port0> 0}}", shape=Mrecord]
	n00000018 [label="vi-output, adsd3500 2-0038\n/dev/video0", shape=box]
	n0000001a [label="{{} | des1_ch_0\n/dev/v4l-subdev8 | {<port0> 0}}", shape=Mrecord]
	n00000030 [label="{{} | adsd3500 7-0038\n/dev/v4l-subdev9 | {<port0> 0}}", shape=Mrecord]
	n00000032 [label="vi-output, adsd3500 7-0038\n/dev/video1", shape=box]
)";

const char *kLateBound = R"(	n00000016 [label="{{} | adsd3500 7-0038\n/dev/v4l-subdev7 | {<port0> 0}}", shape=Mrecord]
	n00000018 [label="vi-output, adsd3500 7-0038\n/dev/video0", shape=box]
	n00000020 [label="vi-output, cam_0\n/dev/video1", shape=box]
	n00000022 [label="{{} | des1_ch_0\n/dev/v4l-subdev2 | {<port0> 0}}", shape=Mrecord]
	n000000a2 [label="{{} | adsd3500 2-0038\n/dev/v4l-subdev22 | {<port0> 0}}", shape=Mrecord]
	n000000a4 [label="vi-output, adsd3500 2-0038\n/dev/video5", shape=box]
)";
}

TEST(Adsd3500MediaNodes, PairsEachVideoWithItsChipsSubdev) {
    const auto nodes = adsd3500MediaNodes(kBoot);
    ASSERT_EQ(nodes.size(), 2u);
    EXPECT_EQ(nodes[0], std::make_pair(std::string("/dev/video0"), std::string("/dev/v4l-subdev7")));
    EXPECT_EQ(nodes[1], std::make_pair(std::string("/dev/video1"), std::string("/dev/v4l-subdev9")));
}

TEST(Adsd3500MediaNodes, KeepsEveryDigitOfALateBoundChip) {
    const auto nodes = adsd3500MediaNodes(kLateBound);
    ASSERT_EQ(nodes.size(), 2u);
    EXPECT_EQ(nodes[0], std::make_pair(std::string("/dev/video5"), std::string("/dev/v4l-subdev22")));
    EXPECT_EQ(nodes[1], std::make_pair(std::string("/dev/video0"), std::string("/dev/v4l-subdev7")));
}

TEST(Adsd3500MediaNodes, SkipsAVideoWithoutASubdev) {
    const auto nodes = adsd3500MediaNodes("\tn1 [label=\"vi-output, adsd3500 2-0038\\n/dev/video0\"]\n");
    EXPECT_TRUE(nodes.empty());
}

TEST(Adsd3500MediaNodes, IgnoresOtherSensors) {
    EXPECT_TRUE(adsd3500MediaNodes("\tn1 [label=\"vi-output, cam_0\\n/dev/video1\"]\n").empty());
}
