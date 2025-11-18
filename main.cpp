#include "tgaimage.h"
#include "math.h"
#include "model.h"
#include "iostream"
#include "dataWrap.h"

const TGAColor white = TGAColor(255, 255, 255, 255);
const TGAColor red   = TGAColor(255, 0,   0,   255);
const TGAColor green   = TGAColor(0, 255,   0,   255);

void Scale(float& x,float& y,TGAImage img){
	x=(x+1.0)*img.get_width()/2.0;
	y=(y+1.0)*img.get_height()/2.0;
}

void clamp(std::array<int,2>& edge,int width,int height){
	edge[0] = std::max(0,std::min(edge[0],width));
	edge[1] = std::max(0,std::min(edge[1],height));
}
// std::array<float,3> cross(std::array<float,3>u,std::array<float,3>v){
// 	std::array<float,3> cross={u[1]*v[2]-u[2]*v[1],u[2]*v[0]-u[0]*v[2],u[0]*v[1]-u[1]*v[0]};
// 	return cross;
// }
std::array<float,3> baryCentric(std::array<float,3>P,std::array<float,3>P0,std::array<float,3>P1,std::array<float,3>P2){
	std::array<float,3>u={P[0]-P2[0],P2[0]-P0[0],P2[0]-P1[0]};
	std::array<float,3>v={P[1]-P2[1],P2[1]-P0[1],P2[1]-P1[1]};
	
	std::array<float,3> factor=cross(u,v);;
	// factor={factor[0]/factor[1],factor[1]/factor[1],1.0};
	//  if (std::abs(u.z)<1) return Vec3f(-1,1,1);
	if(abs(factor[0])<1.0){
		factor= {-1.0,-1.0,-1.0};
	}else{
		factor= {1.0f-factor[1]/factor[0]-factor[2]/factor[0],factor[1]/factor[0],factor[2]/factor[0]};
	}
	
	return factor;
}

void triangle(std::array<float,3>P0,std::array<float,3>P1,std::array<float,3>P2,TGAImage &l, TGAColor color){
	Scale(P0[0],P0[1],l);
	Scale(P1[0],P1[1],l);
	Scale(P2[0],P2[1],l);
	// clamp(std::array<float,2>(P0),l.get_width(),l.get_height());
	auto xMax=int(round(std::max(P2[0],std::max(P0[0],P1[0]))));
	auto xMin=int(round(std::min(P2[0],std::min(P0[0],P1[0]))));
	xMax = std::max(0,std::min(xMax,l.get_width()));
	xMin = std::max(0,std::min(xMin,l.get_width()));

	auto yMax=int(round(std::max(P2[1],std::max(P0[1],P1[1]))));
	auto yMin=int(round(std::min(P2[1],std::min(P0[1],P1[1]))));
	yMax = std::max(0,std::min(yMax,l.get_height()));
	yMin = std::max(0,std::min(yMin,l.get_height()));

	for(int i=xMin;i<=xMax;++i){
		for(int j=yMin;j<=yMax;++j){
			std::array<float,3>P={i,j,1};
			auto factor = baryCentric(P,P0,P1,P2);
			auto sum=factor[0]+factor[1]+factor[2];
			if(factor[0]<0||factor[1]<0||factor[2]<0){
				continue;
			}
			l.set(i,j,color);
		}

	}
}
float getX(float x0, float y0, float x1, float y1,float y ){ 
	auto t=abs((x1-x0)/(y1-y0)); auto dy=abs(y-y0);
	auto x = x0+t*dy;
	if(x>x0&&x>x1 || x<x0&&x<x1){ x=x0-t*dy; } 
	return x; 
} 
void line(int x0, int y0, int x1, int y1, TGAImage &image, TGAColor color) {
    bool steep = false;
    if (std::abs(x0-x1)<std::abs(y0-y1)) {
        std::swap(x0, y0);
        std::swap(x1, y1);
        steep = true;
    }
    if (x0>x1) {
        std::swap(x0, x1);
        std::swap(y0, y1);
    }
    int dx = x1-x0; 
    int dy = y1-y0; 
    int derror2 = std::abs(dy)*2; 
    int error2 = 0; 
	int y = y0;
    for (int x=x0; x<=x1; x++) {
        // float t = (x-x0)/(float)(x1-x0);
        // int y = y0*(1.-t) + y1*t;
        if (steep) {
            image.set(y, x, color);
        } else {
            image.set(x, y, color);
        }
		error2 += derror2; 
        if (error2 > dx) { 
            y += (y1>y0?1:-1); 
            error2 -= dx*2; 
        } 
    }
}
// void triangle(std::array<float,3> P0, std::array<float,3> P1, std::array<float,3> P2, TGAImage &l, TGAColor color) {
//     // 将顶点坐标缩放到屏幕空间
//     Scale(P0[0], P0[1], l);
//     Scale(P1[0], P1[1], l);
//     Scale(P2[0], P2[1], l);

//     // 对顶点按 y 坐标排序：P0.y <= P1.y <= P2.y
//     if (P0[1] > P1[1]) std::swap(P0, P1);
//     if (P0[1] > P2[1]) {
//         std::swap(P2, P0);
//         std::swap(P1, P2);
//     } else if (P1[1] > P2[1]) {
//         std::swap(P2, P1);
//     }

//     // 绘制上半部分三角形 (P0 -> P1)
//     for (int y = int(round(P0[1])); y < int(round(P1[1])); ++y) {
//         std::array<int,2> left, right;

//         auto x = getX(P0[0], P0[1], P2[0], P2[1], y);
//         left = { int(round(x)), y };

//         x = getX(P0[0], P0[1], P1[0], P1[1], y);
//         right = { int(round(x)), y };

//         clamp(left, l.get_width(), l.get_height());
//         clamp(right, l.get_width(), l.get_height());

//         line(left[0], left[1], right[0], right[1], l, color);
//     }

//     // 绘制下半部分三角形 (P1 -> P2)
//     for (int y = int(round(P1[1])); y < int(round(P2[1])); ++y) {
//         std::array<int,2> left, right;

//         auto x = getX(P0[0], P0[1], P2[0], P2[1], y);
//         left = { int(round(x)), y };

//         x = getX(P1[0], P1[1], P2[0], P2[1], y);
//         right = { int(round(x)), y };

//         clamp(left, l.get_width(), l.get_height());
//         clamp(right, l.get_width(), l.get_height());

//         line(left[0], left[1], right[0], right[1], l, color);
//     }

//     // 可以选择绘制三角形边界
//     // line(P0[0], P0[1], P1[0], P1[1], l, color);
//     // line(P1[0], P1[1], P2[0], P2[1], l, color);
//     // line(P2[0], P2[1], P0[0], P0[1], l, color);
// }
int main(int argc, char** argv) {
	TGAImage image(800, 800, TGAImage::RGB);
	// image.set(52, 41, red);
	// for(int i=0;i<100000;++i){
	// line(13, 20, 80, 40, image, white);
  	// line(20, 13, 40, 80, image, red);
  	// line(80, 40, 13, 20, image, red);
	// }
	std::array<std::array<float, 3>, 3> t0 {{
    {10, 70},
    {50, 160},
    {70, 80}
}};

std::array<std::array<float, 3>, 3> t1 {{
    {180, 50},
    {150, 1},
    {70, 180}
}};

std::array<std::array<float, 3>, 3> t2 {{
    {180, 150},
    {120, 160},
    {130, 180}
}};
	// triangle(t0[0], t0[1], t0[2], image, red); 
	// triangle(t1[0], t1[1], t1[2], image, white); 
	// triangle(t2[0], t2[1], t2[2], image, green);
	model obj("/workspaces/reference/tinyrenderer/obj/african_head.obj");
	std::array<float,3> light_dir={0,0,-1};
	for(int i=0;i<obj.getIndicesV().size();++i){
		auto indices=obj.getIndicesV()[i];
		auto point0=obj.getVerice()[indices[0]];
		auto point1=obj.getVerice()[indices[1]];
		auto point2=obj.getVerice()[indices[2]];
		auto n = cross(point1-point0,point1-point2);
		normalize(n);
		float intensity = dot(n,light_dir); 
		// std::cout<<"intensity:"<<intensity<<std::endl;
		// std::cout<<"n:"<<n[0]<<","<<n[1]<<","<<n[2]<<std::endl;
		// std::cout<<"light_dir:"<<light_dir[0]<<","<<light_dir[1]<<","<<light_dir[2]<<std::endl;
		if(intensity<=0.0){
			continue;
		}
		// intensity=1.0;
		triangle(point0,point1,point2,image,TGAColor(intensity*255, intensity*255, intensity*255, 255));
		// std::cout<<"p0:"<<point0[0]<<","<<point0[1]<<std::endl;
		// std::cout<<"p1:"<<point1[0]<<","<<point1[1]<<std::endl;
		// std::cout<<"p2:"<<point2[0]<<","<<point2[1]<<std::endl;
		// Scale(point0[0],point0[1],image);
		// Scale(point1[0],point1[1],image);
		// Scale(point2[0],point2[1],image);
		// line(point0[0], point0[1], point1[0], point1[1], image, white);
		// line(point1[0], point1[1], point2[0], point2[1], image, white);
		// line(point2[0], point2[1], point0[0], point0[1], image, white);
	}
	image.flip_vertically(); // i want to have the origin at the left bottom corner of the image
	image.write_tga_file("output.tga");
	return 0;
}

