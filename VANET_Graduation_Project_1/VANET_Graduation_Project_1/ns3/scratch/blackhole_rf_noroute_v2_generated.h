#pragma once
#include <array>

namespace VanetAiRf {
struct Node {
    int feature, left, right;
    double threshold, probability;
};

static const Node tree0[] = {
    {3, 1, 2, 100.5, 0.46088193456614568},
    {-2, -1, -1, -2, 0},
    {-2, -1, -1, -2, 1},
};
static const Node tree1[] = {
    {5, 1, 2, 50, 0.50000000000000033},
    {-2, -1, -1, -2, 0},
    {-2, -1, -1, -2, 1},
};
static const Node tree2[] = {
    {4, 1, 2, 62, 0.46088193456614551},
    {-2, -1, -1, -2, 0},
    {-2, -1, -1, -2, 1},
};
static const Node tree3[] = {
    {5, 1, 2, 50, 0.21995926680244438},
    {-2, -1, -1, -2, 0},
    {-2, -1, -1, -2, 1},
};
static const Node tree4[] = {
    {5, 1, 2, 50, 0.46088193456614546},
    {-2, -1, -1, -2, 0},
    {-2, -1, -1, -2, 1},
};
static const Node tree5[] = {
    {1, 1, 2, 1.5, 0.2977941176470591},
    {-2, -1, -1, -2, 1},
    {-2, -1, -1, -2, 0},
};
static const Node tree6[] = {
    {4, 1, 2, 22, 0.53399258343634148},
    {-2, -1, -1, -2, 0},
    {-2, -1, -1, -2, 1},
};
static const Node tree7[] = {
    {5, 1, 2, 50, 0.61363636363636387},
    {-2, -1, -1, -2, 0},
    {-2, -1, -1, -2, 1},
};
static const Node tree8[] = {
    {4, 1, 2, 22, 0.61363636363636398},
    {-2, -1, -1, -2, 0},
    {-2, -1, -1, -2, 1},
};
static const Node tree9[] = {
    {4, 1, 4, 62, 0.21995926680244429},
    {3, 2, 3, 3.5, 0},
    {-2, -1, -1, -2, 0},
    {-2, -1, -1, -2, 0},
    {-2, -1, -1, -2, 1},
};
static const Node tree10[] = {
    {4, 1, 2, 22, 0.65363128491620159},
    {-2, -1, -1, -2, 0},
    {-2, -1, -1, -2, 1},
};
static const Node tree11[] = {
    {5, 1, 2, 50, 0.46088193456614579},
    {-2, -1, -1, -2, 0},
    {-2, -1, -1, -2, 1},
};
static const Node tree12[] = {
    {0, 1, 2, 43.5, 0.63467189030362448},
    {-2, -1, -1, -2, 0},
    {0, 3, 10, 99.5, 0.94460641399416911},
    {3, 4, 9, 45.5, 0.75524475524475521},
    {5, 5, 8, 50, 0.9642857142857143},
    {1, 6, 7, 34, 0},
    {-2, -1, -1, -2, 0},
    {-2, -1, -1, -2, 0},
    {-2, -1, -1, -2, 1},
    {-2, -1, -1, -2, 0},
    {0, 11, 14, 158, 0.99447513812154698},
    {1, 12, 13, 76.5, 0.97297297297297292},
    {-2, -1, -1, -2, 1},
    {-2, -1, -1, -2, 0},
    {-2, -1, -1, -2, 1},
};
static const Node tree13[] = {
    {1, 1, 2, 1.5, 0.50000000000000044},
    {-2, -1, -1, -2, 1},
    {-2, -1, -1, -2, 0},
};
static const Node tree14[] = {
    {1, 1, 2, 1.5, 0.41538461538461585},
    {-2, -1, -1, -2, 1},
    {-2, -1, -1, -2, 0},
};
static const Node tree15[] = {
    {4, 1, 2, 22, 0.56380510440835285},
    {-2, -1, -1, -2, 0},
    {-2, -1, -1, -2, 1},
};
static const Node tree16[] = {
    {5, 1, 2, 50, 0.53399258343634171},
    {-2, -1, -1, -2, 0},
    {-2, -1, -1, -2, 1},
};
static const Node tree17[] = {
    {3, 1, 2, 43.5, 0.50000000000000033},
    {-2, -1, -1, -2, 0},
    {4, 3, 4, 22, 0.90647482014388492},
    {-2, -1, -1, -2, 0},
    {-2, -1, -1, -2, 1},
};
static const Node tree18[] = {
    {4, 1, 2, 22, 0.56380510440835307},
    {-2, -1, -1, -2, 0},
    {-2, -1, -1, -2, 1},
};
static const Node tree19[] = {
    {0, 1, 2, 173.5, 0.21995926680244426},
    {-2, -1, -1, -2, 0},
    {-2, -1, -1, -2, 1},
};
static const Node tree20[] = {
    {1, 1, 2, 1.5, 0.56380510440835319},
    {-2, -1, -1, -2, 1},
    {-2, -1, -1, -2, 0},
};
static const Node tree21[] = {
    {5, 1, 2, 50, 0.56380510440835307},
    {-2, -1, -1, -2, 0},
    {-2, -1, -1, -2, 1},
};
static const Node tree22[] = {
    {4, 1, 2, 62, 0.46088193456614585},
    {-2, -1, -1, -2, 0},
    {-2, -1, -1, -2, 1},
};
static const Node tree23[] = {
    {1, 1, 2, 1.5, 0.59016393442622994},
    {-2, -1, -1, -2, 1},
    {-2, -1, -1, -2, 0},
};
static const Node tree24[] = {
    {1, 1, 2, 1.5, 0.36180904522613111},
    {-2, -1, -1, -2, 1},
    {-2, -1, -1, -2, 0},
};
static const Node tree25[] = {
    {3, 1, 2, 43, 0.36180904522613111},
    {-2, -1, -1, -2, 0},
    {4, 3, 4, 22, 0.83720930232558144},
    {-2, -1, -1, -2, 0},
    {-2, -1, -1, -2, 1},
};
static const Node tree26[] = {
    {5, 1, 2, 50, 0.41538461538461607},
    {-2, -1, -1, -2, 0},
    {-2, -1, -1, -2, 1},
};
static const Node tree27[] = {
    {4, 1, 2, 22, 0.53399258343634159},
    {-2, -1, -1, -2, 0},
    {-2, -1, -1, -2, 1},
};
static const Node tree28[] = {
    {0, 1, 2, 43.5, 0.50000000000000044},
    {-2, -1, -1, -2, 0},
    {1, 3, 4, 22, 0.92195121951219516},
    {-2, -1, -1, -2, 1},
    {-2, -1, -1, -2, 0},
};
static const Node tree29[] = {
    {4, 1, 2, 62, 0.56380510440835307},
    {-2, -1, -1, -2, 0},
    {-2, -1, -1, -2, 1},
};
static const Node tree30[] = {
    {4, 1, 2, 22, 0.59016393442622994},
    {-2, -1, -1, -2, 0},
    {-2, -1, -1, -2, 1},
};
static const Node tree31[] = {
    {5, 1, 2, 50, 0.2977941176470591},
    {-2, -1, -1, -2, 0},
    {-2, -1, -1, -2, 1},
};
static const Node tree32[] = {
    {1, 1, 2, 1.5, 0.63467189030362425},
    {-2, -1, -1, -2, 1},
    {-2, -1, -1, -2, 0},
};
static const Node tree33[] = {
    {1, 1, 2, 1.5, 0.36180904522613128},
    {-2, -1, -1, -2, 1},
    {-2, -1, -1, -2, 0},
};
static const Node tree34[] = {
    {4, 1, 2, 22, 0.65363128491620159},
    {-2, -1, -1, -2, 0},
    {-2, -1, -1, -2, 1},
};
static const Node tree35[] = {
    {1, 1, 2, 1.5, 0.2977941176470591},
    {-2, -1, -1, -2, 1},
    {-2, -1, -1, -2, 0},
};
static const Node tree36[] = {
    {1, 1, 2, 1.5, 0.50000000000000011},
    {-2, -1, -1, -2, 1},
    {-2, -1, -1, -2, 0},
};
static const Node tree37[] = {
    {1, 1, 2, 1.5, 0.46088193456614579},
    {-2, -1, -1, -2, 1},
    {-2, -1, -1, -2, 0},
};
static const Node tree38[] = {
    {4, 1, 2, 22, 0.56380510440835307},
    {-2, -1, -1, -2, 0},
    {-2, -1, -1, -2, 1},
};
static const Node tree39[] = {
    {4, 1, 2, 22, 0.53399258343634148},
    {-2, -1, -1, -2, 0},
    {-2, -1, -1, -2, 1},
};
static const Node tree40[] = {
    {4, 1, 2, 22, 0.59016393442622983},
    {-2, -1, -1, -2, 0},
    {-2, -1, -1, -2, 1},
};
static const Node tree41[] = {
    {4, 1, 2, 22, 0.46088193456614557},
    {-2, -1, -1, -2, 0},
    {-2, -1, -1, -2, 1},
};
static const Node tree42[] = {
    {3, 1, 2, 43.5, 0.50000000000000056},
    {-2, -1, -1, -2, 0},
    {4, 3, 4, 22, 0.875},
    {-2, -1, -1, -2, 0},
    {-2, -1, -1, -2, 1},
};
static const Node tree43[] = {
    {5, 1, 2, 50, 0.6136363636363642},
    {-2, -1, -1, -2, 0},
    {-2, -1, -1, -2, 1},
};
static const Node tree44[] = {
    {5, 1, 2, 50, 0.61363636363636398},
    {-2, -1, -1, -2, 0},
    {-2, -1, -1, -2, 1},
};
static const Node tree45[] = {
    {1, 1, 2, 1.5, 0.50000000000000067},
    {-2, -1, -1, -2, 1},
    {-2, -1, -1, -2, 0},
};
static const Node tree46[] = {
    {1, 1, 2, 1.5, 0.63467189030362436},
    {-2, -1, -1, -2, 1},
    {-2, -1, -1, -2, 0},
};
static const Node tree47[] = {
    {1, 1, 2, 1.5, 0.36180904522613122},
    {-2, -1, -1, -2, 1},
    {-2, -1, -1, -2, 0},
};
static const Node tree48[] = {
    {5, 1, 2, 50, 0.46088193456614562},
    {-2, -1, -1, -2, 0},
    {-2, -1, -1, -2, 1},
};
static const Node tree49[] = {
    {5, 1, 2, 50, 0.63467189030362448},
    {-2, -1, -1, -2, 0},
    {-2, -1, -1, -2, 1},
};
static const Node tree50[] = {
    {4, 1, 2, 62, 0.46088193456614557},
    {-2, -1, -1, -2, 0},
    {-2, -1, -1, -2, 1},
};
static const Node tree51[] = {
    {4, 1, 2, 22, 0.50000000000000056},
    {-2, -1, -1, -2, 0},
    {-2, -1, -1, -2, 1},
};
static const Node tree52[] = {
    {3, 1, 2, 43, 0.46088193456614562},
    {-2, -1, -1, -2, 0},
    {5, 3, 6, 50, 0.89010989010989006},
    {0, 4, 5, 44.5, 0},
    {-2, -1, -1, -2, 0},
    {-2, -1, -1, -2, 0},
    {-2, -1, -1, -2, 1},
};
static const Node tree53[] = {
    {5, 1, 2, 50, 0.59016393442622983},
    {-2, -1, -1, -2, 0},
    {-2, -1, -1, -2, 1},
};
static const Node tree54[] = {
    {3, 1, 2, 43.5, 0.59016393442622972},
    {-2, -1, -1, -2, 0},
    {5, 3, 4, 50, 0.92624356775300165},
    {-2, -1, -1, -2, 0},
    {-2, -1, -1, -2, 1},
};
static const Node tree55[] = {
    {1, 1, 2, 1.5, 0.56380510440835307},
    {-2, -1, -1, -2, 1},
    {-2, -1, -1, -2, 0},
};
static const Node tree56[] = {
    {4, 1, 2, 22, 0.70072992700729952},
    {-2, -1, -1, -2, 0},
    {-2, -1, -1, -2, 1},
};
static const Node tree57[] = {
    {1, 1, 2, 1.5, 0.36180904522613117},
    {-2, -1, -1, -2, 1},
    {-2, -1, -1, -2, 0},
};
static const Node tree58[] = {
    {4, 1, 2, 22, 0.46088193456614562},
    {-2, -1, -1, -2, 0},
    {-2, -1, -1, -2, 1},
};
static const Node tree59[] = {
    {1, 1, 2, 1.5, 0.46088193456614568},
    {-2, -1, -1, -2, 1},
    {-2, -1, -1, -2, 0},
};
static const Node tree60[] = {
    {4, 1, 2, 22, 0.6864406779661022},
    {-2, -1, -1, -2, 0},
    {-2, -1, -1, -2, 1},
};
static const Node tree61[] = {
    {5, 1, 2, 50, 0.56380510440835307},
    {-2, -1, -1, -2, 0},
    {-2, -1, -1, -2, 1},
};
static const Node tree62[] = {
    {5, 1, 2, 50, 0.59016393442622994},
    {-2, -1, -1, -2, 0},
    {-2, -1, -1, -2, 1},
};
static const Node tree63[] = {
    {3, 1, 2, 43.5, 0.61363636363636398},
    {-2, -1, -1, -2, 0},
    {1, 3, 4, 22, 0.93396226415094341},
    {-2, -1, -1, -2, 1},
    {1, 5, 6, 44.5, 0},
    {-2, -1, -1, -2, 0},
    {-2, -1, -1, -2, 0},
};
static const Node tree64[] = {
    {1, 1, 2, 1.5, 0.59016393442622983},
    {-2, -1, -1, -2, 1},
    {-2, -1, -1, -2, 0},
};
static const Node tree65[] = {
    {3, 1, 2, 43.5, 0.56380510440835307},
    {-2, -1, -1, -2, 0},
    {1, 3, 4, 22, 0.9274809160305344},
    {-2, -1, -1, -2, 1},
    {-2, -1, -1, -2, 0},
};
static const Node tree66[] = {
    {1, 1, 2, 1.5, 0.50000000000000033},
    {-2, -1, -1, -2, 1},
    {-2, -1, -1, -2, 0},
};
static const Node tree67[] = {
    {5, 1, 2, 50, 0.46088193456614551},
    {-2, -1, -1, -2, 0},
    {-2, -1, -1, -2, 1},
};
static const Node tree68[] = {
    {1, 1, 2, 1.5, 0.59016393442623005},
    {-2, -1, -1, -2, 1},
    {-2, -1, -1, -2, 0},
};
static const Node tree69[] = {
    {1, 1, 2, 1.5, 0.53399258343634171},
    {-2, -1, -1, -2, 1},
    {-2, -1, -1, -2, 0},
};
static const Node tree70[] = {
    {1, 1, 2, 1.5, 0.29779411764705932},
    {-2, -1, -1, -2, 1},
    {2, 3, 4, 0.5, 0},
    {-2, -1, -1, -2, 0},
    {-2, -1, -1, -2, 0},
};
static const Node tree71[] = {
    {0, 1, 2, 101, 0.50000000000000056},
    {-2, -1, -1, -2, 0},
    {-2, -1, -1, -2, 1},
};
static const Node tree72[] = {
    {1, 1, 2, 1.5, 0.41538461538461596},
    {-2, -1, -1, -2, 1},
    {-2, -1, -1, -2, 0},
};
static const Node tree73[] = {
    {0, 1, 2, 43.5, 0.56380510440835319},
    {-2, -1, -1, -2, 0},
    {4, 3, 4, 22, 0.90671641791044766},
    {-2, -1, -1, -2, 0},
    {-2, -1, -1, -2, 1},
};
static const Node tree74[] = {
    {3, 1, 2, 43.5, 0.50000000000000056},
    {-2, -1, -1, -2, 0},
    {5, 3, 6, 50, 0.91084337349397593},
    {0, 4, 5, 44.5, 0},
    {-2, -1, -1, -2, 0},
    {-2, -1, -1, -2, 0},
    {-2, -1, -1, -2, 1},
};
static const Node tree75[] = {
    {1, 1, 2, 1.5, 0.53399258343634137},
    {-2, -1, -1, -2, 1},
    {-2, -1, -1, -2, 0},
};
static const Node tree76[] = {
    {1, 1, 2, 1.5, 0.53399258343634148},
    {-2, -1, -1, -2, 1},
    {-2, -1, -1, -2, 0},
};
static const Node tree77[] = {
    {3, 1, 2, 99, 0.361809045226131},
    {-2, -1, -1, -2, 0},
    {-2, -1, -1, -2, 1},
};
static const Node tree78[] = {
    {4, 1, 2, 62, 0.41538461538461585},
    {-2, -1, -1, -2, 0},
    {-2, -1, -1, -2, 1},
};
static const Node tree79[] = {
    {4, 1, 2, 22, 0.46088193456614568},
    {-2, -1, -1, -2, 0},
    {-2, -1, -1, -2, 1},
};
static const Node tree80[] = {
    {5, 1, 2, 50, 0.56380510440835307},
    {-2, -1, -1, -2, 0},
    {-2, -1, -1, -2, 1},
};
static const Node tree81[] = {
    {5, 1, 2, 50, 0.53399258343634171},
    {-2, -1, -1, -2, 0},
    {-2, -1, -1, -2, 1},
};
static const Node tree82[] = {
    {5, 1, 2, 50, 0.56380510440835319},
    {-2, -1, -1, -2, 0},
    {-2, -1, -1, -2, 1},
};
static const Node tree83[] = {
    {0, 1, 2, 43.5, 0.63467189030362414},
    {-2, -1, -1, -2, 0},
    {1, 3, 4, 12, 0.944606413994169},
    {-2, -1, -1, -2, 1},
    {-2, -1, -1, -2, 0},
};
static const Node tree84[] = {
    {4, 1, 2, 22, 0.29779411764705932},
    {-2, -1, -1, -2, 0},
    {-2, -1, -1, -2, 1},
};
static const Node tree85[] = {
    {5, 1, 2, 50, 0.63467189030362448},
    {-2, -1, -1, -2, 0},
    {-2, -1, -1, -2, 1},
};
static const Node tree86[] = {
    {4, 1, 2, 22, 0.41538461538461607},
    {-2, -1, -1, -2, 0},
    {-2, -1, -1, -2, 1},
};
static const Node tree87[] = {
    {5, 1, 2, 50, 0.53399258343634137},
    {-2, -1, -1, -2, 0},
    {-2, -1, -1, -2, 1},
};
static const Node tree88[] = {
    {5, 1, 2, 50, 0.361809045226131},
    {-2, -1, -1, -2, 0},
    {-2, -1, -1, -2, 1},
};
static const Node tree89[] = {
    {4, 1, 2, 22, 0.65363128491620148},
    {-2, -1, -1, -2, 0},
    {-2, -1, -1, -2, 1},
};
static const Node tree90[] = {
    {1, 1, 2, 1.5, 0.59016393442622994},
    {-2, -1, -1, -2, 1},
    {-2, -1, -1, -2, 0},
};
static const Node tree91[] = {
    {1, 1, 2, 1.5, 0.46088193456614562},
    {-2, -1, -1, -2, 1},
    {-2, -1, -1, -2, 0},
};
static const Node tree92[] = {
    {1, 1, 2, 1.5, 0.29779411764705921},
    {-2, -1, -1, -2, 1},
    {-2, -1, -1, -2, 0},
};
static const Node tree93[] = {
    {5, 1, 2, 50, 0.63467189030362436},
    {-2, -1, -1, -2, 0},
    {-2, -1, -1, -2, 1},
};
static const Node tree94[] = {
    {4, 1, 2, 62, 0.36180904522613117},
    {-2, -1, -1, -2, 0},
    {-2, -1, -1, -2, 1},
};
static const Node tree95[] = {
    {5, 1, 2, 50, 0.50000000000000033},
    {-2, -1, -1, -2, 0},
    {-2, -1, -1, -2, 1},
};
static const Node tree96[] = {
    {5, 1, 2, 50, 0.36180904522613089},
    {-2, -1, -1, -2, 0},
    {-2, -1, -1, -2, 1},
};
static const Node tree97[] = {
    {4, 1, 2, 72.5, 0.2977941176470591},
    {-2, -1, -1, -2, 0},
    {-2, -1, -1, -2, 1},
};
static const Node tree98[] = {
    {5, 1, 2, 50, 0.61363636363636398},
    {-2, -1, -1, -2, 0},
    {-2, -1, -1, -2, 1},
};
static const Node tree99[] = {
    {5, 1, 2, 50, 0.50000000000000033},
    {-2, -1, -1, -2, 0},
    {-2, -1, -1, -2, 1},
};

inline double PredictProbability(
    const std::array<double, 6>& x)
{
    double sum = 0.0;
    {
        const Node* tree = tree0;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree1;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree2;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree3;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree4;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree5;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree6;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree7;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree8;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree9;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree10;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree11;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree12;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree13;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree14;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree15;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree16;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree17;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree18;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree19;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree20;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree21;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree22;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree23;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree24;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree25;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree26;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree27;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree28;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree29;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree30;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree31;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree32;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree33;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree34;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree35;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree36;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree37;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree38;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree39;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree40;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree41;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree42;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree43;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree44;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree45;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree46;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree47;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree48;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree49;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree50;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree51;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree52;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree53;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree54;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree55;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree56;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree57;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree58;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree59;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree60;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree61;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree62;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree63;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree64;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree65;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree66;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree67;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree68;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree69;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree70;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree71;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree72;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree73;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree74;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree75;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree76;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree77;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree78;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree79;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree80;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree81;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree82;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree83;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree84;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree85;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree86;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree87;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree88;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree89;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree90;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree91;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree92;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree93;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree94;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree95;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree96;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree97;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree98;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    {
        const Node* tree = tree99;
        int i = 0;
        while (tree[i].feature >= 0) {
            const Node& n = tree[i];
            i = x[n.feature] <= n.threshold ? n.left : n.right;
        }
        sum += tree[i].probability;
    }
    return sum / 100.0;
}
} // namespace VanetAiRf
