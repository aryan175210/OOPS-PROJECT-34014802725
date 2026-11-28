#include <cstdint>
#include <cmath>
#include <iostream>
#include <vector>
#include <unordered_map>
#include <queue>
#include <fstream>
#include <algorithm>
#include <functional>
#include <cstring>
#include <stdexcept>
#include <iomanip>
#include <sstream>
#include <string>
using namespace std;
namespace ReliefOps {
namespace Inventory {
class ReliefCargo {
    string name; int quantity; double weight;
public:
    ReliefCargo(string n="", int q=0, double w=0):name(n),quantity(q),weight(w){}
    const string& getName() const{return name;} int getQuantity() const{return quantity;} double getWeight() const{return weight;}
    void add(int q){if(q>0) quantity+=q;}
    void deduct(int q){if(q<0 || q>quantity) throw runtime_error("Insufficient cargo: "+name); quantity-=q;}
    ReliefCargo& operator+=(int q){add(q);return *this;}
    ReliefCargo& operator-=(int q){deduct(q);return *this;}
    bool operator==(const ReliefCargo& o) const{return name==o.name;}
    friend ostream& operator<<(ostream& out,const ReliefCargo& c){return out<<quoted(c.name)<<' '<<c.quantity<<' '<<c.weight;}
    friend istream& operator>>(istream& in,ReliefCargo& c){return in>>quoted(c.name)>>c.quantity>>c.weight;}
};
}
namespace Logistics {
inline double calculateDistance(double x1,double y1,double x2,double y2){double dx=x2-x1,dy=y2-y1;return sqrt(dx*dx+dy*dy);}
inline double payloadTons(double kg){return kg/1000.0;}
class IncidentCommander;
class DistributionDepot {
    string depotName; unordered_map<string,int> stock;
public:
    DistributionDepot(string n="Central Depot"):depotName(n){}
    int& stockOf(const string& item){return stock[item];}
    const string& getName()const{return depotName;}
    void restock(const string& item,int q){if(q>0)stock[item]+=q;}
    void dispatch(const string& item,int q){if(q<=0 || stock[item]<q)throw runtime_error("Not enough stock of "+item);stock[item]-=q;}
    friend class IncidentCommander;
};
inline void allocateSupply(DistributionDepot& depot,const string& item,int quantity){depot.restock(item,quantity);}
inline void allocateSupply(DistributionDepot& depot,const string& item,int quantity,int priority){if(priority<=2)depot.restock(item,quantity);else depot.restock(item,quantity/2);}
class IncidentCommander {
public:
    static void emergencyOverride(DistributionDepot& d,const string& item,int q){if(q>0)d.stock[item]+=q;}
};
class CargoOverweightException:public exception{public:const char* what()const noexcept override{return "Cargo exceeds vehicle payload capacity.";}};
class FuelDepletionException:public exception{public:const char* what()const noexcept override{return "Vehicle does not have enough fuel for this route.";}};
class DamagedCorridorException:public exception{public:const char* what()const noexcept override{return "Selected corridor is damaged and unavailable.";}};
class GPSBeacon { double x,y; public: GPSBeacon(double a=0,double b=0):x(a),y(b){} string location()const{ostringstream s;s<<fixed<<setprecision(1)<<'('<<x<<", "<<y<<')';return s.str();}};
class EmergencyLifeSupportUnit { bool active; public: EmergencyLifeSupportUnit(bool a=true):active(a){} bool isActive()const{return active;}};
class ReliefVehicle {
protected:
    string id; double capacityKg, fuel; GPSBeacon gps; EmergencyLifeSupportUnit lifeSupport;
    static int operationalVehicles; static double dispatchedTonnage;
public:
    ReliefVehicle(string i="V-0",double c=1000,double f=100):id(i),capacityKg(c),fuel(f),gps(0,0),lifeSupport(true){++operationalVehicles;}
    virtual ~ReliefVehicle(){--operationalVehicles;}
    virtual string type()const=0;
    virtual double routeTime(double km)const=0;
    virtual void evaluateRoute(double km)const=0;
    void recordDispatch(double kg){dispatchedTonnage+=payloadTons(kg);}
    static int getOperationalVehicles(){return operationalVehicles;}
    static double getDispatchedTonnage(){return dispatchedTonnage;}
    const string& getId()const{return id;}
    double getCapacity()const{return capacityKg;}
};
int ReliefVehicle::operationalVehicles=0; double ReliefVehicle::dispatchedTonnage=0;
class AerialTransport: virtual public ReliefVehicle {public:AerialTransport(string i="A-1",double c=500,double f=80):ReliefVehicle(i,c,f){} string type()const override{return "Aerial";} double routeTime(double km)const override{return km/180.0;} void evaluateRoute(double km)const override{if(fuel<km/3.0)throw FuelDepletionException();cout<<id<<" aerial route "<<km<<" km, ETA "<<routeTime(km)<<" hr\n";}};
class GroundConvoy: virtual public ReliefVehicle {public:GroundConvoy(string i="G-1",double c=5000,double f=200):ReliefVehicle(i,c,f){} string type()const override{return "Ground";} double routeTime(double km)const override{return km/60.0;} void evaluateRoute(double km)const override{if(fuel<km/2.0)throw FuelDepletionException();cout<<id<<" ground route "<<km<<" km, ETA "<<routeTime(km)<<" hr\n";}};
class AmphibiousCraft: public ReliefVehicle {public:AmphibiousCraft(string i="B-1",double c=1500,double f=120):ReliefVehicle(i,c,f){} string type()const override{return "Amphibious";} double routeTime(double km)const override{return km/40.0;} void evaluateRoute(double km)const override{if(fuel<km/2.5)throw FuelDepletionException();cout<<id<<" amphibious route "<<km<<" km, ETA "<<routeTime(km)<<" hr\n";}};
class HybridMedicalVehicle: public AerialTransport, public GroundConvoy {public:HybridMedicalVehicle(string i="H-1"):ReliefVehicle(i,2500,180),AerialTransport(i,2500,180),GroundConvoy(i,2500,180){} string type()const override{return "Hybrid Medical";} double routeTime(double km)const override{return km/90.0;} void evaluateRoute(double km)const override{if(fuel<km/2.0)throw FuelDepletionException();cout<<id<<" hybrid route "<<km<<" km, ETA "<<routeTime(km)<<" hr\n";}};
class TransportVehicle {
    string vehicleId; ReliefOps::Inventory::ReliefCargo* manifest; size_t count;
    static int totalVehicles;
public:
    TransportVehicle(string id,const ReliefOps::Inventory::ReliefCargo* items,size_t n):vehicleId(id),manifest(new ReliefOps::Inventory::ReliefCargo[n]),count(n){for(size_t i=0;i<n;++i)manifest[i]=items[i];++totalVehicles;}
    TransportVehicle(const TransportVehicle& o):vehicleId(o.vehicleId),manifest(new ReliefOps::Inventory::ReliefCargo[o.count]),count(o.count){for(size_t i=0;i<count;++i)manifest[i]=o.manifest[i];++totalVehicles;}
    ~TransportVehicle(){delete[] manifest;--totalVehicles;}
    TransportVehicle& operator=(const TransportVehicle& o){if(this!=&o){auto* p=new ReliefOps::Inventory::ReliefCargo[o.count];for(size_t i=0;i<o.count;++i)p[i]=o.manifest[i];delete[] manifest;manifest=p;count=o.count;vehicleId=o.vehicleId;}return *this;}
    size_t size()const{return count;} const ReliefOps::Inventory::ReliefCargo& at(size_t i)const{return manifest[i];}
    static int getTotalVehicles(){return totalVehicles;}
};
int TransportVehicle::totalVehicles=0;
}
}
namespace ReliefOps { namespace Logistics {
template<class T> class PriorityDispatchQueue {priority_queue<T,vector<T>,greater<T>> q;public:void push(const T& x){q.push(x);} bool empty()const{return q.empty();} T pop(){if(q.empty())throw runtime_error("Queue empty");T x=q.top();q.pop();return x;}};
struct MedicalPriority {bool operator()(const pair<string,int>& a,const pair<string,int>& b)const{return a.second<b.second;}};
ostream& tableRow(ostream& os){return os<<left<<setw(16);}
void saveIncident(const string& file,const string& incident){fstream f(file,ios::in|ios::out|ios::binary);if(!f){ofstream create(file,ios::binary);create.close();f.open(file,ios::in|ios::out|ios::binary);}f.seekp(0,ios::end);streampos old=f.tellp();uint32_t len=static_cast<uint32_t>(incident.size());f.write(reinterpret_cast<const char*>(&len),sizeof(len));f.write(incident.data(),len);if(!f){f.clear();f.seekp(old);f.flush();throw runtime_error("Incident log write failed; rolled back.");}f.flush();}
void readIncidents(const string& file){ifstream f(file,ios::binary);if(!f){cout<<"No previous incident log.\n";return;}while(true){uint32_t len;streampos pos=f.tellg();if(!f.read(reinterpret_cast<char*>(&len),sizeof(len)))break;if(len>100000){f.clear();f.seekg(pos);break;}string s(len,' ');if(!f.read(&s[0],len)){f.clear();f.seekg(pos);break;}cout<<" - "<<s<<'\n';}}
}}
using namespace ReliefOps::Inventory; using namespace ReliefOps::Logistics;
int main(){
    cout<<"==============================================\n  ERL-HUB: Emergency Relief Logistics Hub\n==============================================\n";
    DistributionDepot depot("MAIT Relief Depot");allocateSupply(depot,"Water Kits",100);allocateSupply(depot,"Ration Kits",80);allocateSupply(depot,"Medical Kits",30,1);
    IncidentCommander::emergencyOverride(depot,"Medical Kits",5);
    cout<<"Depot: "<<depot.getName()<<" | Medical kits: "<<depot.stockOf("Medical Kits")<<"\n";
    ReliefCargo cargo("Water Kits",20,2.0);cargo+=5;cargo-=3;cout<<"Cargo record: "<<cargo<<"\n";
    ReliefCargo comparison("Water Kits",1,1.0);cout<<"Cargo identity check (same item): "<<(cargo==comparison?"matched":"different")<<"\n";
    cout<<"Estimated depot-to-relief-site distance: "<<calculateDistance(0,0,3,4)<<" km\n";
    ReliefCargo manifestItems[]={ReliefCargo("Water Kits",20,2.0),ReliefCargo("Medical Kits",10,1.5)};
    {TransportVehicle original("TR-01",manifestItems,2);TransportVehicle copy=original;cout<<"Dynamic manifest deep copy created. Entries: "<<copy.size()<<"\n";}
    depot.dispatch("Water Kits",22);depot.dispatch("Medical Kits",10);
    AerialTransport helicopter("AIR-01");GroundConvoy truck("GR-01");AmphibiousCraft boat("AMP-01");HybridMedicalVehicle hybrid("HYB-01");
    vector<ReliefVehicle*> fleet={&helicopter,&truck,&boat,&hybrid};
    cout<<"\nRoute evaluation (runtime polymorphism):\n";
    for(auto* v:fleet){try{v->evaluateRoute(60);}catch(const exception& e){cerr<<e.what()<<'\n';}}
    try{double loadKg=2800;if(loadKg>truck.getCapacity())throw CargoOverweightException();truck.recordDispatch(loadKg);cout<<"Dispatched "<<payloadTons(loadKg)<<" metric tons.\n";}catch(const exception& e){cerr<<"Dispatch error: "<<e.what()<<'\n';}
    try{throw DamagedCorridorException();}catch(const exception& e){cout<<"Safety check: "<<e.what()<<'\n';}
    vector<pair<string,int>> medicalNeeds={{"Trauma kit",1},{"Oxygen",0},{"Bandages",2}};sort(medicalNeeds.begin(),medicalNeeds.end(),MedicalPriority());
    cout<<"\nPriority medical dispatch (lower number = more urgent):\n";for_each(medicalNeeds.begin(),medicalNeeds.end(),[](const auto& p){cout<<"  "<<left<<setw(14)<<p.first<<" priority "<<p.second<<'\n';});
    PriorityDispatchQueue<int> queue;queue.push(3);queue.push(1);queue.push(2);cout<<"\nGeneric priority queue order: ";while(!queue.empty())cout<<queue.pop()<<' ';
    cout<<"\n\nVehicle fleet summary:\n";cout<<tableRow<<"Vehicle ID"<<setw(20)<<"Vehicle Type"<<"Payload (kg)\n";for(auto* v:fleet)cout<<left<<setw(16)<<v->getId()<<setw(20)<<v->type()<<v->getCapacity()<<'\n';
    string incident="Relief convoy dispatched from MAIT Relief Depot; 22 water kits and 10 medical kits allocated.";saveIncident("incident_log.bin",incident);
    cout<<"\nSaved incident to incident_log.bin. Incident history:\n";readIncidents("incident_log.bin");
    cout<<"\nActive vehicles: "<<ReliefVehicle::getOperationalVehicles()<<" | Total dispatched: "<<ReliefVehicle::getDispatchedTonnage()<<" metric tons\n";
    cout<<"Project demonstration completed.\n";return 0;
}
