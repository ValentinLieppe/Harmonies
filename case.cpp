//
//  case.cpp
//  Harmonies
//
//  Created by Valentin Lieppe on 06/05/2026.
//

#include "case.h"
#include <iostream>
#include <vector>
#include <tuple>
#include <algorithm>

bool estUneCase(int q, int r, int s) {
    std::vector<std::tuple<int,int,int>> coords = {
        {-2,-1,3}, {-2,0,2}, {-2,1,1}, {-2,2,0}, {-2,3,-1},
        {-1,-1,2}, {-1,0,1}, {-1,1,0}, {-1,2,-1},
        {0,-2,2}, {0,-1,1}, {0,0,0}, {0,1,-1}, {0,2,-2},
        {1,-2,1}, {1,-1,0}, {1,0,-1}, {1,1,-2},
        {2,-3,1}, {2,-2,0}, {2,-1,-1}, {2,0,-2}, {2,1,-3}
    };
    return std::find(coords.begin(), coords.end(),
                     std::make_tuple(q,r,s)) != coords.end();
}
