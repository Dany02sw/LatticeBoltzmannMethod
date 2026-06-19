#include <iostream>
#include <format>

#include "velocity_sets/velocity_sets.hpp"

static_assert(lbm::velocity::VelocitySet1D<D1Q3>, "D1Q3 should satisfy VelocitySet1D");
static_assert(lbm::velocity::VelocitySet2D<D2Q9>, "D2Q9 should satisfy VelocitySet2D");
static_assert(lbm::velocity::VelocitySet3D<D3Q19>, "D3Q19 should satisfy VelocitySet3D");

int main(){
    
    D2Q9 vel_set;
    std::cout << std::format("Hello C++23 via format!\n");
    std::cout << std::format("cx[0] = {}; cy[0] = {}\n", vel_set.cx[0], vel_set.cy[0]);
    std::cout << "D = " << vel_set.D 
              << ";\nQ = " << vel_set.Q 
              << std::endl;
    return 0;
};