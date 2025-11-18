#include "model.h"
#include <iostream>
#include <fstream>
#include <sstream>
model::model(const std::string obj_path)
{
    std::ifstream in;
    std::cout<<obj_path<<std::endl;
    in.open(obj_path,std::ifstream::in);
    if(in.fail()){
        return;
    }
    
    std::string line;
    while(!in.eof()){
        // std::istringstream iss(line.c_str());
        std::getline(in,line);
        if(!line.compare(0,2,"v ")){
            // std::cout<<line<<std::endl;
            std::string prefix;
            float x,y,z;
            std::istringstream iss(line);
            iss>>prefix>>x>>y>>z;
            // std::cout<<"v:"<<x<<","<<y<<","<<z<<std::endl;
            std::array<float, 3> vertex= {x,y,z};
            vertices.push_back(vertex);
        }else if(!line.compare(0,2,"vn ")){
            // std::cout<<line<<std::endl;
            std::string prefix;
            float x,y,z;
            std::istringstream iss(line);
            iss>>prefix>>x>>y>>z;
            // std::cout<<"v:"<<x<<","<<y<<","<<z<<std::endl;
            std::array<float, 3> n= {x,y,z};
            normal.push_back(n);
        }else if(!line.compare(0,2,"f ")){
            int v,vt,vn;
            std::string prefix;
            char splash;
            std::istringstream iss(line);
            iss>>prefix;
            std::array<int, 3> vs;
            std::array<int, 3> vts;
            std::array<int, 3> vns;
            int i = 0;
            // std::cout<<"iss:"<<prefix<<std::endl;
            while(iss>>v>>splash>>vt>>splash>>vn){
                // std::cout<<"iss:"<<v<<","<<vt<<","<<vn<<std::endl;
                vs[i]=v-1;
                vts[i]=vt-1;
                vns[i]=vn-1;
                ++i;
            }
            // std::cout<<"vs:"<<vs[0]<<","<<vs[1]<<","<<vs[2]<<std::endl;
            indices_v.push_back(vs);
            indices_t.push_back(vts);
            indices_n.push_back(vns);
        }
    }
    // auto ret = in.open();
}

model::~model()
{
    vertices.clear();
    indices_n.clear();
    indices_v.clear();
    indices_t.clear();
}