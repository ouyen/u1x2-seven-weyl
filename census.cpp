// Enumerate ordered maximal-minor charts; see README for the proof.
#include <algorithm>
#include <array>
#include <cstdlib>
#include <iostream>
#include <numeric>
#include <map>
#include <set>
#include <vector>

using Row = std::array<int,5>;
struct Point {
    int x,y;
    bool operator<(Point b) const {
        return x==b.x ? y<b.y : x<b.x;
    }
};
using Spectrum = std::array<Point,7>;
int det(Point a, Point b) { return a.x*b.y-a.y*b.x; }
int cube(int x) { return x*x*x; }

// Sorted five-tuples completing (d,0) to an anomaly-free row.
std::vector<Row> rows(int d) {
    std::vector<Row> out;
    for(int a=-d;a<=d;++a)
    for(int b=a;b<=d;++b)
    for(int c=b;c<=d;++c) {
        int s=-d-a-b-c, t=-cube(d)-cube(a)-cube(b)-cube(c);
        for(int e=std::max(c,s-d);2*e<=s;++e)
            if(cube(e)+cube(s-e)==t) out.push_back({a,b,c,e,s-e});
    }
    return out;
}

// For every ordered maximal pair take coordinates in that chart,
// scaled by d. Sorting forgets the labels of all seven particles.
Spectrum canonical(const Spectrum& q,int d) {
    std::set<Spectrum> charts;
    for(auto u:q) for(auto v:q) {
        int sign=det(u,v)/(d*d);
        if(!sign) continue;
        Spectrum z;
        for(int i=0;i<7;++i)
            z[i]={sign*det(q[i],v)/d,sign*det(u,q[i])/d};
        std::sort(z.begin(),z.end());
        charts.insert(z);
    }
    return *charts.begin();
}

// Lift chart coordinates to a basis of the saturated row lattice.
Spectrum lift(const Spectrum& z,int d) {
    for(int g=1;g<=d;++g) if(d%g==0)
    for(int r=0;r<d/g;++r) {
        Spectrum q;
        int i=0;
        for(auto [a,b]:z) {
            if(b%g || (g*a+r*b)%d) break;
            q[i++]={(g*a+r*b)/d,b/g};
        }
        if(i==7) return q;
    }
    std::abort(); // primitive integral minors guarantee a lift
}

// Place each second-row entry once, pruning impossible partial charts.
void place(const Row& a, const Row& b, int d, Spectrum& z,
           std::set<Spectrum>& classes, int i=0, int used=0,
           int factor=0, int xxy=0, int xyy=0) {
    if(i==5) {
        if(!xxy && !xyy && factor==1) classes.insert(canonical(z,d));
        return;
    }
    for(int k=0;k<5;++k) {
        if(used & (1<<k)) continue;
        if(k && b[k]==b[k-1] && !(used & (1<<(k-1)))) continue;
        int x=a[i],y=b[k];
        if((!x && !y) || (x==-d && !y) || (!x && y==-d)) continue;
        if(i && x==a[i-1] && y<z[i+1].y) continue;
        int f=std::gcd(std::gcd(i ? factor : d,x),y);
        bool ok=true;
        for(int j=2;j<i+2;++j) {
            int m=det({x,y},z[j]);
            if((x==-z[j].x && y==-z[j].y) || m%d || std::abs(m)>d*d) {
                ok=false;
                break;
            }
            f=std::gcd(f,m/d);
        }
        if(ok) {
            z[i+2]={x,y};
            place(a,b,d,z,classes,i+1,used|(1<<k),f,xxy+x*x*y,xyy+x*y*y);
        }
    }
}

std::set<Spectrum> search(int d) {
    auto list=rows(d);
    std::set<Spectrum> classes;
    Spectrum z={Point{d,0},Point{0,d}};
    // For fixed a, let g=gcd(d,a_i), h=d/g. Integrality of
    // minors implies b == s*(a/g) modulo h for some s.
    for(int g=1;g<=d;++g) if(d%g==0) {
        int h=d/g;
        auto residues=[h](Row row) {
            for(int& v:row) v=(v%h+h)%h;
            std::sort(row.begin(),row.end());
            return row;
        };
        std::map<Row,std::vector<Row>> index;
        for(auto b:list) index[residues(b)].push_back(b);
        for(auto a:list) {
            int divisor=d;
            for(int v:a) divisor=std::gcd(divisor,v);
            if(divisor!=g) continue;
            std::set<Row> seen;
            for(int s=0;s<h;++s) {
                Row r=a;
                for(int& v:r) v=v/g*s;
                r=residues(r);
                auto it=index.find(r);
                if(it==index.end() || !seen.insert(r).second) continue;
                for(const auto& b:it->second)
                    if(!(b<a)) place(a,b,d,z,classes);
            }
        }
    }
    return classes;
}

int main(int argc,char** argv) {
    int limit=argc==2 ? std::atoi(argv[1]) : 20;
    if(argc>2 || limit<1 || limit>100) return 2;
    std::cout<<"height,x1,y1,x2,y2,x3,y3,x4,y4,x5,y5,x6,y6,x7,y7\n";
    for(int d=1;d<=limit;++d) {
        for(auto z:search(d)) {
            std::cout<<d;
            for(auto [x,y]:lift(z,d)) std::cout<<','<<x<<','<<y;
            std::cout<<'\n';
        }
    }
}
