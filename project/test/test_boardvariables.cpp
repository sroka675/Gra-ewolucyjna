#include "gtest/gtest.h"

#include "boardvariables.hpp"

#include <chrono>
#include <filesystem>
#include <fstream>
#include <string>

namespace {

std::filesystem::path temporaryTestFilename() {
    const auto timestamp =
        std::chrono::steady_clock::now().time_since_epoch().count();
    return "boardvariables-" + std::to_string(timestamp);
}

struct TemporaryFile {
    std::filesystem::path filename = temporaryTestFilename();
    bool levelsDirectoryExisted = std::filesystem::exists("levels");

    ~TemporaryFile() {
        std::error_code error;
        std::filesystem::remove(
            std::filesystem::path("levels") / (filename.string() + ".txt"),
            error);
        if (!levelsDirectoryExisted) {
            std::filesystem::remove("levels", error);
        }
    }
};

} // namespace

TEST(BoardVariablesTest, PossibleGoalsAreStored) {
    std::vector<Pole> cele(2);
    BoardVariables board(cele, {}, {}, {}, {10, 8});

    ASSERT_EQ(board.getCele().size(), 2U);
    EXPECT_EQ(board.getCele()[0].getTiletype(), 0);
    EXPECT_EQ(board.getCele()[1].getTiletype(), 0);
}

TEST(BoardVariablesTest, PossibleSpawnsAreStored) {
    std::vector<Pole> possiblespawns(3);
    BoardVariables board({}, possiblespawns, {}, {}, {10, 8});

    ASSERT_EQ(board.getPossibleSpawns().size(), 3U);
    EXPECT_EQ(board.getPossibleSpawns()[0].getTiletype(), 0);
}

TEST(BoardVariablesTest, StartTraitsAreStored) {
    Cechy startcechy;
    startcechy.setCecha(0, 0.25f);
    BoardVariables board({}, {}, startcechy, {}, {10, 8});

    EXPECT_EQ(board.getStartCechy().getWektorCech()[0], 0.25f);
}

TEST(BoardVariablesTest, EndTraitsAreStored) {
    std::vector<Cechy> endcechy(2);
    BoardVariables board({}, {}, {}, endcechy, {10, 8});

    ASSERT_EQ(board.getEndCechy().size(), 2U);
    EXPECT_EQ(board.getEndCechy()[1].getWektorCech()[3], 0.5f);
}

TEST(BoardVariablesTest, BoardSizeIsStored) {
    BoardVariables board({}, {}, {}, {}, {12, 7});

    EXPECT_EQ(board.getWielkoscPlanszy().first, 12);
    EXPECT_EQ(board.getWielkoscPlanszy().second, 7);
}

TEST(BoardVariablesTest, InvalidSizeUpdateKeepsPreviousSize) {
    BoardVariables board;

    EXPECT_THROW(
        board.setWielkoscPlanszy({0, 7}),
        std::invalid_argument);
    EXPECT_EQ(board.getWielkoscPlanszy(), std::make_pair(1, 1));
}

TEST(BoardVariablesTest, SavesLoadsAndDeletesUsingProvidedFilename) {
    TemporaryFile file;
    Cechy start;
    start.setCecha(0, 0.1f);
    start.setCecha(1, 0.2f);
    Cechy end;
    end.setCecha(2, 0.8f);
    BoardVariables original(
        {Pole(1), Pole(2)},
        {Pole(3)},
        {start},
        {end},
        {12, 7});

    original.zapiszDoPliku(file.filename.string() + ".json");
    const BoardVariables loaded =
        BoardVariables::wczytajZPliku(file.filename);

    ASSERT_EQ(loaded.getWielkoscPlanszy(), std::make_pair(12, 7));
    ASSERT_EQ(loaded.getCele().size(), 2U);
    EXPECT_EQ(loaded.getCele()[1].getTiletype(), 2);
    ASSERT_EQ(loaded.getPossibleSpawns().size(), 1U);
    EXPECT_EQ(loaded.getPossibleSpawns()[0].getTiletype(), 3);
    EXPECT_FLOAT_EQ(loaded.getStartCechy()[0], 0.1f);
    EXPECT_FLOAT_EQ(loaded.getStartCechy()[1], 0.2f);
    ASSERT_EQ(loaded.getEndCechy().size(), 1U);
    EXPECT_FLOAT_EQ(loaded.getEndCechy()[0][2], 0.8f);

    BoardVariables::usunPlik(file.filename.string() + ".data");
    EXPECT_FALSE(
        std::filesystem::exists(
            std::filesystem::path("levels") / (file.filename.string() + ".txt")));

    EXPECT_THROW(
        original.zapiszDoPliku(std::filesystem::path("..") / file.filename),
        std::invalid_argument);
}

TEST(BoardVariablesTest, RejectsInvalidFileFormat) {
    TemporaryFile file;
    std::filesystem::create_directories("levels");
    {
        std::ofstream output(
            std::filesystem::path("levels") / (file.filename.string() + ".txt"));
        ASSERT_TRUE(output);
        output << "not a board variables file\n";
    }

    EXPECT_THROW(
        BoardVariables::wczytajZPliku(file.filename.string() + ".json"),
        std::runtime_error);
}

TEST(BoardVariablesTest, RejectsMultipleStartingTraitObjects) {
    TemporaryFile file;
    std::filesystem::create_directories("levels");
    {
        std::ofstream output(
            std::filesystem::path("levels") / (file.filename.string() + ".txt"));
        ASSERT_TRUE(output);
        output << "BOARD_VARIABLES_V1\n"
               << "1 1\n"
               << "CELE 0\n"
               << "POSSIBLE_SPAWNS 0\n"
               << "START_CECHY 2\n";
    }

    EXPECT_THROW(
        BoardVariables::wczytajZPliku(file.filename),
        std::runtime_error);
}
