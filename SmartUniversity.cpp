#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>

using namespace std;

// arxikopoihsh synartisewn
void addStudent();
void addProfessor();
void addClassroom();
void addDevice();
void addTechnician();
void printAll();
void reserveClassroom();
void simulateSensors();
void addCourse();
void assignStudentToCourse();
// ========KLASEIS========
// klash person
class Person {
protected:
    string name;
    int id;
    string email;
public:
// arxikos constructor
    Person() {
        name = "";
        id = 0;
        email = "";
    }
// constructor me n, i, e
    Person(string n, int i, string e) {
        name = n;
        id = i;
        email = e;
    }
// virtual destrctor
    virtual ~Person() {}
// setters kai getters 
void setName(string n) {
    name = n;
}
void setId(int i) {
    id = i;
}
void setEmail(string e) {
    email = e;
}
string getName() const {
    return name;
}
int getId() const {
    return id;
}
string getEmail() const {
    return email;
}
// virtual print function 
virtual void print() const {
    std::cout<<"Name: "<<name<<std::endl;
    std::cout<<"ID: "<<id<<std::endl;
    std::cout<<"Email: "<<email<<std::endl;

}
friend ostream& operator<<(ostream& out, const Person& p) {
    p.print();
    return out;
}
};

// klash Student 

class Student : public Person {
private: 
    int semester;
    double average;

    static int synolikoiStudents;
public:
    Student() : Person() {
        semester = 1;
        average = 0.0;
synolikoiStudents++;
    }
    Student(string n, int i, string e, int s, double a) : Person(n, i, e) {
        semester = s;
        average = a;
synolikoiStudents++;
    }
~Student() {
    synolikoiStudents--;
}
void print() const override {
    std::cout<<"[Student]"<<std::endl; 
    Person::print();
    std::cout<<"Semester: "<<semester<<std::endl;
    std::cout<<"Average: "<<average<<std::endl;
}
bool operator==(const Student& s) const {
    return id == s.id;
} 
static int getSynolikoiStudents() {
    return synolikoiStudents;
}
};
int Student::synolikoiStudents = 0;
// klash Professor
class Professor : public Person {
private:
    string eidikothta;
    int courseCount;
public:
    Professor() : Person() {
        eidikothta = "";
        courseCount = 0;
    }
    Professor(string n, int i, string e, string eid, int c) : Person(n, i, e) {
        eidikothta = eid;
        courseCount = c;
    }
void print() const override {
    std::cout<<"[Professor]"<<std::endl;
    Person::print();
    std::cout<<"Eidikothta: "<<eidikothta<<std::endl;
    std::cout<<"Course Count: "<<courseCount<<std::endl;
}
};  
// klash Technician
class Technician : public Person {
private:
    string ergasthrio;
    string vardia;
public:
    Technician() : Person() {
        ergasthrio = "";
        vardia = "";
    }
    Technician(string n, int i, string e, string erg, string var) : Person(n, i, e) {
        ergasthrio = erg;
        vardia = var;
    }
    void print() const override {
        std::cout<<"[Technician]"<<std::endl;
        Person::print();
        std::cout<<"Ergasthrio: "<<ergasthrio<<std::endl;
        std::cout<<"Vardia: "<<vardia<<std::endl;
    }
};
// klash Device
class Device {
    protected:
    int id;
    string location;
    public:
    Device(int i = 0, string loc = "") : id(i), location(loc) {}
    virtual double getValue() const = 0;
    virtual void print() const = 0;
    virtual ~Device() {}
    virtual string getType() { return "Device"; }
    int getDeviceId() const { return id; }
    string getLocation() const { return location; }
};
// klash Sensor
class Sensor : public Device {
    protected:
    double value;
    public: 
    Sensor(int i, string loc, double v = 0) : Device(i, loc), value(v) {}
    void setValue(double v) {value = v;}
};
// klash Thermostaths
class Thermostaths : public Sensor {
public:
Thermostaths(int i, string loc, double v) : Sensor(i, loc, v) {}
double getValue() const override {
    return value;

} 
void print() const override {
std::cout<<"Temprature Sensor ID: "<<id<<std::endl;
std::cout<<"Location: "<<location<<std::endl;
std::cout<<"Temrature: "<<value<<" C"<<std::endl;
}
string getType() override { return "Thermostaths";}
};
// klash Camera
class Camera : public Device {
public:
Camera(int i, string loc) : Device(i, loc) {} 
double getValue() const override {
    return 1;
}
void print() const override {
    std::cout<<"Camera ID: "<<id<<std::endl;
    std::cout<<"Location: "<<location<<std::endl;
    std::cout<<"Camera Energh: "<<std::endl;
}
string getType() override { return "Camera";}
};
// klash Classroom
class Classroom {
    public:
    string classCode; 
    int capacity;
    bool reserved;
    string courseName;
    int professorID;
    Device* sensors[10];
    int sensorCount;
    Classroom() {
        classCode = "";
        capacity = 0;
        reserved = false;
        courseName = "";
        professorID = 0;
        sensorCount = 0;
    }
    void addSensor(Device* d) {
        if (sensorCount < 10) sensors[sensorCount++] = d;
    }
    void printSensors() {
        for (int i = 0; i < sensorCount; i++) {
            sensors[i]->print();
        }
    }
};
// klash uni
class University {
    private: 
    string name;
    public:
    Classroom* classrooms[100];
    int classroomCount;
    University() {
        name = "Smart UOWM";
        classroomCount = 0;
    }
    University(string n) {
        name = n;
        classroomCount = 0;
    }
    void addClassroom(Classroom* c) {
        classrooms[classroomCount++] = c;
    }
    string getName() const { return name; }
};
// klash eksipnh aithousa 
class DeviceUser {
public:
virtual void userDevice() = 0;
};                      
class SmartClassroom : public Classroom, public DeviceUser {
    public:
    void userDevice() override {
        std::cout<<"Smart classroom is controlling IoT devices!\n";
    }
};
// klash xrhsths syskeuhs

class SmartProfessor : public Professor , public DeviceUser {
    public: 
    SmartProfessor(string n, int i, string e, string eid, int c) : Professor(n, i, e, eid, c) {}
    void userDevice() override {
        std::cout<<"Using Smart Device\n";
    }
};
// klash mathima
class Course {
    public:
    string courseName;
    Student* students[50];
    int studentCount;
    Course() {
        courseName = "";
        studentCount = 0;
    }
    Course(string n) {
        courseName = n;
        studentCount = 0;
    }
    void addStudent(Student* s) {
        students[studentCount++] = s;
    }
    void printStudents() {
        std::cout<<"Course: "<<courseName<<std::endl;
        for (int i = 0; i < studentCount; i++) {
            students[i]->print();
            std::cout<<std::endl;
        }
    }
};
// arrays apothikeushs
Person* people[100];
int peopleCount = 0;
University university("Smart University Ecosytstem");
Device* devices[100];
int deviceCount = 0;
Course* courses[50];
int courseCount = 0;
Student* students[100];
int studentCount = 0;
// protyph synartish
template <typename T> 
class Repository {
private:
     T* items[100];
     int count;
public:
     Repository() {
     count = 0;
}
void add(T* obj) {
        items[count++] = obj;
}
void printAll() {
    for (int i = 0; i < count; i++) {
        items[i]->print();
    }
}
};
// synartisi main
int main() {
    SmartClassroom sc;
    sc.classCode = "SMART";
    sc.capacity = 100;
    sc.userDevice(); 

    int choice;
    do {
        std::cout<<"\n1. Add Student";
        std::cout<<"\n2. Add Professor";
        std::cout<<"\n3. Add Technician";
        std::cout<<"\n4. Add Classroom";
        std::cout<<"\n5. Add IoT Device";
        std::cout<<"\n6. Reserve Classroom";
        std::cout<<"\n7. Simulate Sensors";
        std::cout<<"\n8. Add Course";
        std::cout<<"\n9. Assign student to course";
        std::cout<<"\n10. Print All";
        std::cout<<"\n0. Exit\n";
        std::cout<<"Choose (0-10): ";
        std::cin>>choice;
        switch (choice) {
            case 1:
            addStudent(); break;
            case 2: 
            addProfessor(); break;
            case 3:
            addTechnician(); break;
            case 4:
            addClassroom(); break;
            case 5:
            addDevice(); break;
            case 6:
            reserveClassroom(); break;
            case 7: 
            simulateSensors(); break;
            case 8:
            addCourse(); break;
            case 9:
            assignStudentToCourse(); break;
            case 10:
            printAll(); break;
        }
    } while (choice != 0);
    for (int i = 0; i < peopleCount; i++) {
        delete people[i];
    }
    for (int i = 0; i < university.classroomCount; i++) {
        delete university.classrooms[i];
    }
    for (int i = 0; i < deviceCount; i++) {
        delete devices[i];
    }
    for (int i = 0; i < courseCount; i++) {
        delete courses[i];
    }
    return 0;
}
// synartiseis 
void addStudent() {
    string name, email;
    int id, semester;
    double avg;
// onoma
    std::cout<<"Name: ";
    std::cin.ignore();
    getline(cin, name);
// eisagwgh id
    std::cout<<"ID: ";
    std::cin>>id;
// eiagwgh email
    std::cout<<"Email: ";
    std::cin>>email;
// ejamhno
    std::cout<<"Semester: ";
    std::cin>>semester;
// mesos oros
    std::cout<<"Average: ";
    std::cin>>avg;
// apotelesma eiagwghs
    Student* s = new Student(name, id, email, semester, avg);
    people[peopleCount++] = s;
    students[studentCount++] = s;
    std::cout<<"Student added successfully!\n";
}
void addProfessor() {
    string name, email, eidikothta;
    int id, numCourses;
// onoma
    std::cout<<"Name: ";
    std::cin.ignore();
    getline(cin, name);
// eiagwgh id
    std::cout<<"ID: ";
    std::cin>>id;
// eisagwgh email
    std::cout<<"Email: ";
    std::cin>>email;
// eidikothta
    std::cout<<"Eidikothta: ";
    std::cin.ignore();
    getline(cin, eidikothta);
// course count 
    std::cout<<"Course Count: ";
    std::cin>>numCourses;
// apotelesma eiagwghs
    people[peopleCount++] = new Professor(name, id, email, eidikothta, numCourses);
    std::cout<<"Professor added successfully!\n"<<std::endl;
}
void addClassroom() {
    string code;
    int capacity;
// kwdikos
    std::cout<<"Class Code: ";
    std::cin>>code;
// xwritikothta
    std::cout<<"Capacity: ";
    std::cin>>capacity;
// apotelesma eiagwghs
    Classroom* c = new Classroom();
    c->classCode = code;
    c->capacity = capacity;
    c->reserved = false;
    university.addClassroom(c);
    std::cout<<"Classroom added succesfully!"<<std::endl;
}
void addDevice () {
    int type;
    double value;
    int id;
    string location;
// thermostaths / camera
    std::cout<<"\n1. Thermostaths\n2. Camera\n";
    std::cin>>type;
    std::cout<<"Device ID: ";
    std::cin>>id;
    std::cout<<"Location: ";
    std::cin.ignore();
    getline(cin, location);
if (type ==1) {
    std::cout<<"Temprature: ";
    std::cin>>value;
   devices[deviceCount++] = new Thermostaths(id, location, value);
   std::cout<<"Thermostaths added succesfully!"<<std::endl;

} else if (type == 2) {
    devices[deviceCount++] = new Camera(id, location);
    std::cout<<"Camera added succesfully!"<<std::endl;
}
}

void printAll() {        
    Repository<Person> personRepo;
    for (int i = 0; i < peopleCount; i++) {
        personRepo.add(people[i]);
    }
    Repository<Device> deviceRepo;
    for (int i = 0; i < deviceCount; i++) {
        deviceRepo.add(devices[i]);
    }
    std::cout<<"\n----  PEOPLE  ----\n"<<std::endl;
    personRepo.printAll();
    std::cout<<"\n----  CLASSROOMS ----\n"<<std::endl;
        for (int i = 0; i < university.classroomCount; i++) {
            std::cout<<"Room Code: "<<university.classrooms[i]->classCode<<std::endl;
            std::cout<<"Capacity: "<<university.classrooms[i]->capacity<<std::endl;
            std::cout<<"Status: ";
            if (university.classrooms[i]->reserved) {
                std::cout<<"Occupied\n";
            } else {
                std::cout<<"Free\n";
            }
            if (university.classrooms[i]->reserved) {
                std::cout<<"By course: "<<university.classrooms[i]->courseName<<std::endl;
                std::cout<<"By Professor: "<<university.classrooms[i]->professorID<<std::endl;
            }
        }
        std::cout<<"\n----  DEVICES  ----\n"<<std::endl;
        deviceRepo.printAll();
// statistika
    std::cout<<"\n----  STATISTICS  ----\n";
    std::cout<<"\nTotal People: "<<peopleCount<<std::endl;
    std::cout<<"Total Students: "<<Student::getSynolikoiStudents()<<std::endl;
    std::cout<<"Total Classrooms: "<<university.classroomCount<<std::endl;
    std::cout<<"Total Devices: "<<deviceCount<<std::endl;
   
         }
// eisagwgh texnikou
void addTechnician() {
    string name, email, ergasthrio, vardia;
    int id;
    std::cout<<"Name: ";
    std::cin.ignore();
    getline(cin, name);
    std::cout<<"ID: ";
    std::cin>>id;
    std::cout<<"Email: ";
    std::cin>>email;
    std::cout<<"Ergasthrio: ";
    std::cin.ignore();
    getline(cin, ergasthrio);
    std::cout<<"Vardia: ";
    getline(cin, vardia);
    people[peopleCount++] = new Technician(name, id, email, ergasthrio, vardia);
    std::cout<<"Technician added succesfully!\n";
}
// eisagwgh krathsh aithousas
void reserveClassroom() {
    string code;
    std::cout<<"Classroom Code: ";
    std::cin>>code;
    for (int i = 0; i < university.classroomCount; i++) {
        if (university.classrooms[i]->classCode == code) {
            university.classrooms[i]->reserved = true;
            std::cout<<"Course Name: ";
            std::cin.ignore();
            getline(cin, university.classrooms[i]->courseName);
            std::cout<<"Professor ID: ";
            std::cin>>university.classrooms[i]->professorID;
            std::cout<<"Classroom reserved!\n";
            return;
        }
    }
    std::cout<<"Classroom not found!\n";
}
// synartisi prosomiosis aisthithrwn 
void simulateSensors() {
    srand(time(0));
    std::cout<<"\t----  SENSOR SIMULATION  ----\n";
    for (int i = 0; i < deviceCount; i++) {
        if (devices[i]->getType() == "Thermostaths") {
            double temp = 20.0 + (rand() % 100) / 10.0;
            std::cout<<"Device "<<devices[i]->getDeviceId()<<" | Location: "<<devices[i]->getLocation()<<" | Temprature: "<<temp<<" C"<<std::endl;
        } else {
            std::cout<<"Device "<<devices[i]->getDeviceId()<<" | Location: "<<devices[i]->getLocation()<<" Camera Energh "<<std::endl;
                }
    }
    std::cout<<"Simulation Completed.\n";
}
// synartisi eisagwgh mathimatos
void addCourse() {
    string name;
    std::cout<<"Course Name: ";
    std::cin.ignore();
    getline(cin, name);
    courses[courseCount++] = new Course(name);
    std::cout<<"Course added successfully!\n";
}
// synartish eggrafhs mathitwn
void assignStudentToCourse() {
    int studentID;
    string courseName;
    std::cout<<"Student ID: ";
    std::cin>>studentID;
    std::cout<<"Course Name: ";
    std::cin.ignore();
    getline(cin, courseName);
    Student* foundStudent = NULL;
    for (int i = 0; i < studentCount; i++) {
        if (students[i]->getId() == studentID) {
            foundStudent = students[i];
            break;
        }
    }
    if (foundStudent == NULL) {
        std::cout<<"Student not found!\n";
        return;
    }
    for (int i = 0; i < courseCount; i++) {
        if (courses[i]->courseName == courseName) {
            courses[i]->addStudent(foundStudent);
            std::cout<<"Student assigned successfully!\n"<<std::endl;
            return;
        }
    }
    std::cout<<"Course not found!\n";
}
