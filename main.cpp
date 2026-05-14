#include<iostream>
#include<cmath>
#include<functional>
#include<vector>
#include "/usr/include/nlohmann/json.hpp"
#include"/usr/include/boost/math/tools/minima.hpp"
// y" + siny = 0 

double Runge_2(std::function<double(double, double)> dxdt, std::function<double(double, double)> dydt, double y, double x, double step){

    std::vector<double> y_vec; 
    std::vector<double> x_vec;
    std::vector<double> t_vec;

    double y0 = y; double x0 = x;

    for(int i = 0; i < 100000; i++){

        double k_y = dydt(y0, x0);
        double k_x = dxdt(y0, x0);
        double y_new = y0 + k_y*step/2;
        double x_new = x0 + dxdt(x0 + k_x*step/2, y0 + k_y*step/2)*step;
        y_vec.push_back(y_new);
        x_vec.push_back(x_new);
        t_vec.push_back(i*step);
        x0 = x_new; y0 = y_new;
        std::cout << y_new << " "; 
    }

    return 0; 
}

double dxdt(double y, double x) {
    return -sin(y);  // x' = -sin(y)
}

double dydt(double y, double x) {
    return x;  // x' = -sin(y)
}

int main(){
    //x = y'
    //x'= - siny
    //y' = x 
    //x'(0) = - sin(y(0) = 0) = 0
    //y'(0) = x(0) = 1
    

    //Решаю задачу 
    //x'(0) = 0 y'(0) = 1
    //x = y'
    //x'= - siny

    Runge_2(dxdt, dydt, 1.0, 0.0, 0.01);


    return 0; 
}