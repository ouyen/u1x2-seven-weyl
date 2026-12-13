// Second enumeration, entirely in physical integer charge coordinates.
// Anchors (g,0),(r,h). Sort remaining y values, choose three x
// values, then solve the linear and XYY equations for the other two.
#include <algorithm>
#include <array>
#include <cstdlib>
#include <iostream>
#include <numeric>

using Vec = std::array<int,7>;
int cube(int a) {return a*a*a;}

void finish(const Vec& y, Vec& x, int d) {
    int a=-x[0]-x[1]-x[2]-x[3]-x[4], b=0;
    for(int i=1;i<=4;++i) b-=x[i]*y[i]*y[i];
    int num=b-a*y[6]*y[6], den=y[5]*y[5]-y[6]*y[6];
    if(num%den) return;
    x[5]=num/den;
    x[6]=a-x[5];
    if(std::abs(x[5])>2*d || std::abs(x[6])>2*d) return;
    int cubic=0,mixed=0,divisor=0;
    for(int i=0;i<7;++i) {
        cubic+=cube(x[i]);
        mixed+=x[i]*x[i]*y[i];
    }
    if(cubic || mixed) return;
    for(int i=0;i<7;++i) {
        if(!x[i] && !y[i]) return;
        for(int j=0;j<i;++j) {
            if(x[i]==-x[j] && y[i]==-y[j]) return;
            int p=x[i]*y[j]-x[j]*y[i];
            if(std::abs(p)>d) return;
            divisor=std::gcd(divisor,p);
        }
    }
    if(divisor!=1) return;
    std::cout<<d;
    for(int i=0;i<7;++i) std::cout<<','<<x[i]<<','<<y[i];
    std::cout<<'\n';
}

void horizontal(Vec y,int limit) {
    int h=y[1], common=h;
    for(int t:y) common=std::gcd(common,t);
    if(common!=1) return;
    for(int i=2;i<=5;++i)
        if(std::abs(y[i])!=std::abs(y[6])) {std::swap(y[i],y[5]);break;}
    // Equal magnitudes force all five to have magnitude h by sum y^3 / sum y.
    // Then XYY = -g*h^2, which cannot vanish.
    if(std::abs(y[5])==std::abs(y[6])) return;
    for(int g=1;g*h<=limit;++g) for(int r=0;r<h;++r) {
        Vec x={g,r}, lo{},hi{};
        for(int i=2;i<=6;++i) {
            int c=r*y[i];
            lo[i]=(c>=0 ? (c+h-1)/h : c/h)-g;
            hi[i]=(c>=0 ? c/h : (c-h+1)/h)+g;
        }
        for(x[2]=lo[2];x[2]<=hi[2];++x[2])
        for(x[3]=lo[3];x[3]<=hi[3];++x[3])
        for(x[4]=lo[4];x[4]<=hi[4];++x[4]) {
            finish(y,x,g*h);
        }
    }
}

int main(int argc,char** argv) {
    int limit=argc==2 ? std::atoi(argv[1]) : 20;
    if(argc>2 || limit<1 || limit>100) return 2;
    for(int h=1;h<=limit;++h) {
        Vec y={0,h};
        for(y[2]=-h;y[2]<=h;++y[2])
        for(y[3]=y[2];y[3]<=h;++y[3])
        for(y[4]=y[3];y[4]<=h;++y[4])
        for(y[5]=y[4];y[5]<=h;++y[5]) {
            y[6]=-h-y[2]-y[3]-y[4]-y[5];
            if(y[6]<y[5]) break;
            if(y[6]>h) continue;
            int total=0;
            for(int v:y) total+=cube(v);
            if(total==0) horizontal(y,limit);
        }
    }
}
