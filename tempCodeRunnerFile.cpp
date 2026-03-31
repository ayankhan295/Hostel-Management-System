/*
    Hostel Management System
    Demonstrates OOP in C++: Classes, Constructors, Destructors,
    Deep Copy, Static/Const Members, Dynamic Memory, Operator Overloading
*/

#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

// -----------------------------------------------------------
// Utility functions used throughout the program
// -----------------------------------------------------------
void cls() { system("clear"); }  // clears the terminal screen

void printLine(char c = '-', int n = 46)
{
    cout << "  ";
    for (int i = 0; i < n; i++) cout << c;
    cout << "\n";
}

// keeps asking until user enters a valid number in range
int getInt(const string &msg, int lo, int hi)
{
    int v;
    while (true)
    {
        cout << msg;
        if (cin >> v && v >= lo && v <= hi) { cin.ignore(1000,'\n'); return v; }
        cin.clear(); cin.ignore(1000,'\n');
        cout << "  Enter " << lo << "-" << hi << "\n";
    }
}

void waitEnter()
{
    cout << "\n  Press Enter...";
    cin.ignore(1000,'\n'); cin.get();
}

// -----------------------------------------------------------
// Class: Date
// Stores a calendar date, used inside Room and Complaint
// -----------------------------------------------------------
class Date
{
    int day, month, year;
public:
    // default constructor sets date to 01/01/2024
    Date() : day(1), month(1), year(2024) {}

    // parameterized constructor
    Date(int d, int m, int y) : day(d), month(m), year(y) {}

    // copy constructor
    Date(const Date &o) : day(o.day), month(o.month), year(o.year) {}

    // assignment operator returns *this so assignments can be chained
    Date &operator=(const Date &o)
    {
        if (this != &o) { day=o.day; month=o.month; year=o.year; }
        return *this;
    }

    ~Date() {}

    // friend function so cout << date prints it nicely
    friend ostream &operator<<(ostream &out, const Date &d)
    {
        out << setfill('0') << setw(2) << d.day << "/"
            << setw(2) << d.month << "/" << d.year << setfill(' ');
        return out;
    }
};

// -----------------------------------------------------------
// Class: Student
// Holds all information about one student.
// phone is stored as a raw char* to demonstrate dynamic memory.
// -----------------------------------------------------------
class Student
{
    int    id;
    string name, cnic, department;
    int    year, roomId;
    bool   isActive;

    const int enrollYear;     // cannot change after object is created
    static int totalStudents; // shared counter across all Student objects

    char *phone;              // dynamically allocated character array

public:
    // default constructor - needed when creating empty arrays
    Student() : id(0), name(""), cnic(""), department(""),
                year(1), roomId(0), isActive(false),
                enrollYear(2024), phone(nullptr) {}

    // main constructor - allocates phone on the heap
    Student(int i, const string &n, const string &c,
            const string &d, int yr, const string &ph)
        : id(i), name(n), cnic(c), department(d), year(yr),
          roomId(0), isActive(true), enrollYear(2024)
    {
        phone = new char[ph.size() + 1];
        for (int k = 0; k < (int)ph.size(); k++) phone[k] = ph[k];
        phone[ph.size()] = '\0';
        totalStudents++;
    }

    // deep copy constructor - allocates its OWN memory for phone
    // (shallow copy would just copy the pointer - both objects would
    //  point to the same memory, causing a crash when one is deleted)
    Student(const Student &o)
        : id(o.id), name(o.name), cnic(o.cnic), department(o.department),
          year(o.year), roomId(o.roomId), isActive(o.isActive),
          enrollYear(o.enrollYear)
    {
        if (o.phone)
        {
            int len = 0;
            while (o.phone[len]) len++;
            phone = new char[len + 1];
            for (int k = 0; k <= len; k++) phone[k] = o.phone[k];
        }
        else phone = nullptr;
        totalStudents++;
    }

    // assignment operator - first frees old memory, then deep copies
    Student &operator=(const Student &o)
    {
        if (this == &o) return *this;
        delete[] phone;
        id=o.id; name=o.name; cnic=o.cnic;
        department=o.department; year=o.year;
        roomId=o.roomId; isActive=o.isActive;
        if (o.phone)
        {
            int len = 0;
            while (o.phone[len]) len++;
            phone = new char[len + 1];
            for (int k = 0; k <= len; k++) phone[k] = o.phone[k];
        }
        else phone = nullptr;
        return *this;
    }

    // destructor - frees the heap memory for phone
    ~Student()
    {
        delete[] phone;
        phone = nullptr;
        if (totalStudents > 0) totalStudents--;
    }

    // --- getters ---
    int    getId()     const { return id;     }
    string getName()   const { return name;   }
    int    getRoomId() const { return roomId; }
    string getPhone()  const { return phone ? string(phone) : "N/A"; }

    // --- setters ---
    void setName(const string &n)  { this->name = n; }
    void setPhone(const string &p)
    {
        delete[] phone;
        phone = new char[p.size()+1];
        for (int k = 0; k < (int)p.size(); k++) phone[k] = p[k];
        phone[p.size()] = '\0';
    }
    void assignRoom(int rid) { roomId = rid; }
    void vacateRoom()        { roomId = 0;   }

    // static method - can be called without an object: Student::getTotal()
    static int getTotal() { return totalStudents; }

    // == operator compares two students by their ID
    bool operator==(const Student &o) const { return this->id == o.id; }

    // [] operator lets you access student fields by index number
    string operator[](int i) const
    {
        if (i == 0) return name;
        if (i == 1) return department;
        return cnic;
    }

    // friend << so we can write: cout << student
    friend ostream &operator<<(ostream &out, const Student &s)
    {
        out << "  ID         : " << s.id << "\n"
            << "  Name       : " << s.name << "\n"
            << "  CNIC       : " << s.cnic << "\n"
            << "  Department : " << s.department << "\n"
            << "  Year       : " << s.year << "\n"
            << "  Phone      : " << (s.phone ? s.phone : "N/A") << "\n"
            << "  Room       : " << (s.roomId ? to_string(s.roomId) : "Not Assigned") << "\n"
            << "  Status     : " << (s.isActive ? "Active" : "Inactive") << "\n";
        return out;
    }

    void display() const { printLine(); cout << *this; printLine(); }
};
int Student::totalStudents = 0;

// -----------------------------------------------------------
// Class: Room
// Member functions are declared here but defined below the class
// to show separation of declaration and definition.
// occupantIds is a dynamic array storing IDs of students in the room.
// -----------------------------------------------------------
class Room
{
    int    id, floor, capacity, occupancy;
    string type;
    double rent;
    bool   hasAC, hasWifi;
    Date   addedOn;       // Date object stored inside Room
    int   *occupantIds;   // dynamic array on the heap
    static int totalRooms;

public:
    Room();
    Room(int id, int fl, const string &t, double r, bool ac, bool wifi);
    Room(const Room &o);
    Room &operator=(const Room &o);
    ~Room();

    int    getId()        const;
    double getRent()      const;
    int    getCapacity()  const;
    bool   isAvailable()  const;
    static int getTotal();

    bool addOccupant(int sid);
    bool removeOccupant(int sid);

    bool operator==(const Room &o) const { return id == o.id; }

    friend ostream &operator<<(ostream &out, const Room &r);
    void display() const;
};
int Room::totalRooms = 0;

// --- Room method definitions (outside the class body) ---

Room::Room() : id(0), floor(0), capacity(1), occupancy(0),
               type("Single"), rent(0), hasAC(false), hasWifi(false),
               addedOn(), occupantIds(nullptr) {}

Room::Room(int i, int fl, const string &t, double r, bool ac, bool wifi)
    : id(i), floor(fl), capacity(1), occupancy(0),
      type(t), rent(r), hasAC(ac), hasWifi(wifi), addedOn()
{
    if      (t == "Double") capacity = 2;
    else if (t == "Triple") capacity = 3;
    else if (t == "Dorm")   capacity = 6;
    else                    capacity = 1;

    // allocate array to track which student IDs are in this room
    occupantIds = new int[capacity];
    for (int k = 0; k < capacity; k++) occupantIds[k] = 0;
    totalRooms++;
}

// deep copy - allocates a brand new occupantIds array
Room::Room(const Room &o)
    : id(o.id), floor(o.floor), capacity(o.capacity),
      occupancy(o.occupancy), type(o.type), rent(o.rent),
      hasAC(o.hasAC), hasWifi(o.hasWifi), addedOn(o.addedOn)
{
    if (o.occupantIds)
    {
        occupantIds = new int[capacity];
        for (int k = 0; k < capacity; k++) occupantIds[k] = o.occupantIds[k];
    }
    else occupantIds = nullptr;
    totalRooms++;
}

Room &Room::operator=(const Room &o)
{
    if (this == &o) return *this;
    delete[] occupantIds;
    id=o.id; floor=o.floor; capacity=o.capacity;
    occupancy=o.occupancy; type=o.type; rent=o.rent;
    hasAC=o.hasAC; hasWifi=o.hasWifi; addedOn=o.addedOn;
    if (o.occupantIds)
    {
        occupantIds = new int[capacity];
        for (int k = 0; k < capacity; k++) occupantIds[k] = o.occupantIds[k];
    }
    else occupantIds = nullptr;
    return *this;
}

// destructor frees the dynamically allocated occupantIds array
Room::~Room()
{
    delete[] occupantIds;
    occupantIds = nullptr;
    if (totalRooms > 0) totalRooms--;
}

int    Room::getId()       const { return id;              }
double Room::getRent()     const { return rent;            }
int    Room::getCapacity() const { return capacity;        }
bool   Room::isAvailable() const { return occupancy < capacity; }
int    Room::getTotal()          { return totalRooms;      }

// finds a free slot in the array and stores the student ID there
bool Room::addOccupant(int sid)
{
    if (!isAvailable()) return false;
    for (int k = 0; k < capacity; k++)
        if (occupantIds[k] == 0) { occupantIds[k]=sid; occupancy++; return true; }
    return false;
}

// clears the student's ID from the occupants array
bool Room::removeOccupant(int sid)
{
    for (int k = 0; k < capacity; k++)
        if (occupantIds[k] == sid) { occupantIds[k]=0; occupancy--; return true; }
    return false;
}

ostream &operator<<(ostream &out, const Room &r)
{
    out << "  Room ID    : " << r.id << "\n"
        << "  Floor      : " << r.floor << "\n"
        << "  Type       : " << r.type << "\n"
        << "  Capacity   : " << r.capacity << "\n"
        << "  Occupied   : " << r.occupancy << "\n"
        << "  Status     : " << (r.isAvailable() ? "Available" : "Full") << "\n"
        << "  Rent/Month : PKR " << fixed << setprecision(0) << r.rent << "\n"
        << "  AC         : " << (r.hasAC   ? "Yes" : "No") << "\n"
        << "  WiFi       : " << (r.hasWifi ? "Yes" : "No") << "\n"
        << "  Added On   : " << r.addedOn << "\n";
    return out;
}
void Room::display() const { printLine(); cout << *this; printLine(); }

// -----------------------------------------------------------
// Class: FeeRecord
// Tracks how much a student owes and how much they have paid.
// operator+ combines two fee records (used for total calculations).
// -----------------------------------------------------------
class FeeRecord
{
    int    studentId;
    double totalDue, paid;
public:
    FeeRecord() : studentId(0), totalDue(0), paid(0) {}
    FeeRecord(int sid, double due) : studentId(sid), totalDue(due), paid(0) {}
    FeeRecord(const FeeRecord &f) : studentId(f.studentId), totalDue(f.totalDue), paid(f.paid) {}

    FeeRecord &operator=(const FeeRecord &f)
    {
        if (this==&f) return *this;
        studentId=f.studentId; totalDue=f.totalDue; paid=f.paid;
        return *this;
    }
    ~FeeRecord() {}

    int    getSid()     const { return studentId;       }
    double getDue()     const { return totalDue;        }
    double getPaid()    const { return paid;            }
    double getBalance() const { return totalDue - paid; }

    void setDue(double d) { totalDue = d;       }
    void pay(double amt)  { if (amt > 0) paid += amt; }

    // adds two fee records together, returns a new FeeRecord
    FeeRecord operator+(const FeeRecord &o) const
    {
        FeeRecord r;
        r.studentId = studentId;
        r.totalDue  = totalDue + o.totalDue;
        r.paid      = paid     + o.paid;
        return r;
    }

    void display() const
    {
        printLine();
        cout << fixed << setprecision(2);
        cout << "  Student ID : " << studentId        << "\n"
             << "  Total Due  : PKR " << totalDue     << "\n"
             << "  Paid       : PKR " << paid          << "\n"
             << "  Balance    : PKR " << getBalance()  << "\n";
        printLine();
    }
};

// -----------------------------------------------------------
// Class: Complaint
// Stores a student complaint along with the date it was filed.
// Status: 0=Pending, 1=In Progress, 2=Resolved
// -----------------------------------------------------------
class Complaint
{
    int    id, studentId, status;
    string description;
    Date   filedOn;          // Date object stored inside Complaint
    static int totalComplaints;
public:
    Complaint() : id(0), studentId(0), status(0), description(""), filedOn() {}

    Complaint(int i, int sid, const string &desc, const Date &d)
        : id(i), studentId(sid), status(0), description(desc), filedOn(d)
    { totalComplaints++; }

    Complaint(const Complaint &c)
        : id(c.id), studentId(c.studentId), status(c.status),
          description(c.description), filedOn(c.filedOn)
    { totalComplaints++; }

    Complaint &operator=(const Complaint &c)
    {
        if (this==&c) return *this;
        id=c.id; studentId=c.studentId; status=c.status;
        description=c.description; filedOn=c.filedOn;
        return *this;
    }
    ~Complaint() { if (totalComplaints > 0) totalComplaints--; }

    int  getId()     const { return id;        }
    int  getSid()    const { return studentId; }
    int  getStatus() const { return status;    }
    void updateStatus(int s) { status = s;     }
    static int getTotal()    { return totalComplaints; }

    string statusStr() const
    {
        if (status == 0) return "Pending";
        if (status == 1) return "In Progress";
        return "Resolved";
    }

    friend ostream &operator<<(ostream &out, const Complaint &c)
    {
        out << "  ID          : " << c.id          << "\n"
            << "  Student ID  : " << c.studentId   << "\n"
            << "  Filed On    : " << c.filedOn      << "\n"
            << "  Status      : " << c.statusStr()  << "\n"
            << "  Description : " << c.description  << "\n";
        return out;
    }
    void display() const { printLine(); cout << *this; printLine(); }
};
int Complaint::totalComplaints = 0;

// -----------------------------------------------------------
// Class: Hostel
// The main controller class. Manages all students, rooms,
// fees, and complaints using dynamically allocated arrays.
// When an array gets full it is automatically doubled in size.
// -----------------------------------------------------------
class Hostel
{
    string hostelName;

    Student   *students;
    Room      *rooms;
    FeeRecord *fees;
    Complaint *complaints;

    int stuCount, stuCap;
    int roomCount, roomCap;
    int feeCount, cmpCount, cmpCap;
    int nextSid, nextCid;

    static int hostelCount;

    // --- private helpers to grow arrays when full ---
    void growStudents()
    {
        stuCap *= 2;
        Student *tmp = new Student[stuCap];
        for (int i = 0; i < stuCount; i++) tmp[i] = students[i];
        delete[] students; students = tmp;
    }
    void growRooms()
    {
        roomCap *= 2;
        Room *tmp = new Room[roomCap];
        for (int i = 0; i < roomCount; i++) tmp[i] = rooms[i];
        delete[] rooms; rooms = tmp;
    }
    void growComplaints()
    {
        cmpCap *= 2;
        Complaint *tmp = new Complaint[cmpCap];
        for (int i = 0; i < cmpCount; i++) tmp[i] = complaints[i];
        delete[] complaints; complaints = tmp;
    }

    // --- search helpers - return index or -1 if not found ---
    int findStu(int id)  const
    { for(int i=0;i<stuCount;i++)  if(students[i].getId()==id)   return i; return -1; }
    int findRoom(int id) const
    { for(int i=0;i<roomCount;i++) if(rooms[i].getId()==id)      return i; return -1; }
    int findFee(int sid) const
    { for(int i=0;i<feeCount;i++)  if(fees[i].getSid()==sid)     return i; return -1; }

    // prints the hostel name banner at the top of every screen
    void banner() const
    {
        cout << "\n"; printLine('=');
        cout << "  " << hostelName << "\n";
        cout << "  Hostel Management System\n";
        printLine('='); cout << "\n";
    }

    // -------------------------------------------------------
    // Student Management Menu
    // Options: Add / View All / Search / Update / Remove
    // -------------------------------------------------------
    void studentMenu()
    {
        while (true)
        {
            cls(); banner();
            cout << "  STUDENT MANAGEMENT\n"; printLine();
            cout << "  1. Add Student\n"
                 << "  2. View All Students\n"
                 << "  3. Search Student\n"
                 << "  4. Update Student\n"
                 << "  5. Remove Student\n"
                 << "  0. Back\n"; printLine();
            int ch = getInt("\n  Enter choice: ", 0, 5);
            if (ch == 0) return;

            if (ch == 1)
            {
                cls(); banner();
                cout << "  ADD STUDENT\n"; printLine();
                string name, cnic, dept, ph;
                cout << "  Name       : "; getline(cin, name);
                cout << "  CNIC       : "; getline(cin, cnic);
                cout << "  Department : "; getline(cin, dept);
                int yr = getInt("  Year (1-6): ", 1, 6);
                cout << "  Phone      : "; getline(cin, ph);

                if (stuCount == stuCap) growStudents();
                int sid = nextSid++;
                students[stuCount] = Student(sid, name, cnic, dept, yr, ph);
                fees[feeCount]     = FeeRecord(sid, 0);
                feeCount++; stuCount++;
                cout << "  [OK] Student added (ID=" << sid << ")\n";
                waitEnter();
            }
            else if (ch == 2)
            {
                cls(); banner();
                if (stuCount == 0) { cout << "  No students registered.\n"; }
                for (int i = 0; i < stuCount; i++) students[i].display();
                cout << "  Total Students: " << Student::getTotal() << "\n";
                waitEnter();
            }
            else if (ch == 3)
            {
                cls(); banner();
                cout << "  SEARCH STUDENT\n"; printLine();
                int id  = getInt("  Student ID: ", 1000, 99999);
                int idx = findStu(id);
                if (idx == -1) cout << "  [!] Not found.\n";
                else students[idx].display();
                waitEnter();
            }
            else if (ch == 4)
            {
                cls(); banner();
                cout << "  UPDATE STUDENT\n"; printLine();
                int id  = getInt("  Student ID: ", 1000, 99999);
                int idx = findStu(id);
                if (idx == -1) { cout << "  [!] Not found.\n"; waitEnter(); continue; }
                string n, ph;
                cout << "  New Name  (Enter=skip): "; getline(cin, n);
                cout << "  New Phone (Enter=skip): "; getline(cin, ph);
                Student *sp = &students[idx]; // pointer to student
                if (!n.empty())  sp->setName(n);
                if (!ph.empty()) sp->setPhone(ph);
                cout << "  [OK] Updated.\n"; waitEnter();
            }
            else
            {
                cls(); banner();
                cout << "  REMOVE STUDENT\n"; printLine();
                int id  = getInt("  Student ID: ", 1000, 99999);
                int idx = findStu(id);
                if (idx == -1) { cout << "  [!] Not found.\n"; waitEnter(); continue; }
                for (int i = idx; i < stuCount-1; i++) students[i] = students[i+1];
                stuCount--;
                cout << "  [OK] Student removed.\n"; waitEnter();
            }
        }
    }

    // -------------------------------------------------------
    // Room Management Menu
    // Options: Add / View All / View Available / Search
    // -------------------------------------------------------
    void roomMenu()
    {
        while (true)
        {
            cls(); banner();
            cout << "  ROOM MANAGEMENT\n"; printLine();
            cout << "  1. Add Room\n"
                 << "  2. View All Rooms\n"
                 << "  3. View Available Rooms\n"
                 << "  4. Search Room\n"
                 << "  0. Back\n"; printLine();
            int ch = getInt("\n  Enter choice: ", 0, 4);
            if (ch == 0) return;

            if (ch == 1)
            {
                cls(); banner();
                cout << "  ADD ROOM\n"; printLine();
                int id = getInt("  Room ID   : ", 1, 9999);
                if (findRoom(id) != -1) { cout << "  [!] ID already exists.\n"; waitEnter(); continue; }
                int fl = getInt("  Floor     : ", 1, 20);
                cout << "  Type: 1=Single  2=Double  3=Triple  4=Dorm\n";
                int tc = getInt("  Choice    : ", 1, 4);
                string types[] = {"Single","Double","Triple","Dorm"};
                double rent; cout << "  Rent/Month: "; cin >> rent; cin.ignore(1000,'\n');
                int ac   = getInt("  AC   (1=Yes/0=No): ", 0, 1);
                int wifi = getInt("  WiFi (1=Yes/0=No): ", 0, 1);
                if (roomCount == roomCap) growRooms();
                rooms[roomCount++] = Room(id, fl, types[tc-1], rent, ac==1, wifi==1);
                cout << "  [OK] Room " << id << " added.\n"; waitEnter();
            }
            else
            {
                cls(); banner();
                bool availOnly = (ch == 3);

                // option 4 - search by ID
                if (ch == 4)
                {
                    cout << "  SEARCH ROOM\n"; printLine();
                    int id  = getInt("  Room ID: ", 1, 9999);
                    int idx = findRoom(id);
                    if (idx == -1) cout << "  [!] Not found.\n";
                    else rooms[idx].display();
                    waitEnter(); continue;
                }

                bool found = false;
                for (int i = 0; i < roomCount; i++)
                {
                    if (availOnly && !rooms[i].isAvailable()) continue;
                    rooms[i].display(); found = true;
                }
                if (!found) cout << "  No rooms found.\n";
                cout << "  Total Rooms: " << Room::getTotal() << "\n";
                waitEnter();
            }
        }
    }

    // -------------------------------------------------------
    // Room Allocation Menu
    // Options: Assign room / Vacate room / View occupants
    // -------------------------------------------------------
    void allocationMenu()
    {
        while (true)
        {
            cls(); banner();
            cout << "  ROOM ALLOCATION\n"; printLine();
            cout << "  1. Assign Room to Student\n"
                 << "  2. Vacate Room\n"
                 << "  3. View Room Occupants\n"
                 << "  0. Back\n"; printLine();
            int ch = getInt("\n  Enter choice: ", 0, 3);
            if (ch == 0) return;

            cls(); banner();
            if (ch == 1)
            {
                cout << "  ASSIGN ROOM\n"; printLine();
                int sid = getInt("  Student ID: ", 1000, 99999);
                int rid = getInt("  Room ID   : ", 1, 9999);
                int si = findStu(sid), ri = findRoom(rid);
                if (si==-1 || ri==-1) { cout<<"  [!] Student or Room not found.\n"; waitEnter(); continue; }

                Student *sp = &students[si];  // use pointer to access student
                Room    *rp = &rooms[ri];     // use pointer to access room

                if (sp->getRoomId())          { cout<<"  [!] Student already in room "<<sp->getRoomId()<<".\n"; }
                else if (!rp->isAvailable())  { cout<<"  [!] Room is full.\n"; }
                else
                {
                    rp->addOccupant(sid);
                    sp->assignRoom(rid);
                    int fi = findFee(sid);
                    if (fi != -1) fees[fi].setDue(rp->getRent() * 12);
                    cout << "  [OK] Room " << rid << " assigned to " << sp->getName() << ".\n";
                }
            }
            else if (ch == 2)
            {
                cout << "  VACATE ROOM\n"; printLine();
                int sid = getInt("  Student ID: ", 1000, 99999);
                int si  = findStu(sid);
                if (si == -1) { cout<<"  [!] Student not found.\n"; waitEnter(); continue; }
                Student *sp = &students[si];
                if (!sp->getRoomId()) { cout<<"  [!] Student has no room assigned.\n"; }
                else
                {
                    int ri = findRoom(sp->getRoomId());
                    if (ri != -1) rooms[ri].removeOccupant(sid);
                    int fi = findFee(sid);
                    if (fi != -1) fees[fi].setDue(0);
                    cout << "  [OK] " << sp->getName() << " vacated the room.\n";
                    sp->vacateRoom();
                }
            }
            else
            {
                // show every room and list which students are in it
                cout << "  ROOM OCCUPANTS\n"; printLine();
                for (int i = 0; i < roomCount; i++)
                {
                    cout << "  Room " << rooms[i].getId() << ":\n";
                    bool anyone = false;
                    for (int j = 0; j < stuCount; j++)
                        if (students[j].getRoomId() == rooms[i].getId())
                        {
                            cout << "    - [" << students[j].getId() << "] "
                                 << students[j].getName() << "\n";
                            anyone = true;
                        }
                    if (!anyone) cout << "    (vacant)\n";
                }
            }
            waitEnter();
        }
    }

    // -------------------------------------------------------
    // Fee Management Menu
    // Options: Record payment / View status / View defaulters
    // -------------------------------------------------------
    void feeMenu()
    {
        while (true)
        {
            cls(); banner();
            cout << "  FEE MANAGEMENT\n"; printLine();
            cout << "  1. Record Payment\n"
                 << "  2. View Fee Status\n"
                 << "  3. View Defaulters\n"
                 << "  0. Back\n"; printLine();
            int ch = getInt("\n  Enter choice: ", 0, 3);
            if (ch == 0) return;

            cls(); banner();
            if (ch == 1)
            {
                cout << "  RECORD PAYMENT\n"; printLine();
                int sid = getInt("  Student ID   : ", 1000, 99999);
                int fi  = findFee(sid);
                if (fi == -1) { cout << "  [!] Fee record not found.\n"; waitEnter(); continue; }
                double amt; cout << "  Amount (PKR) : "; cin >> amt; cin.ignore(1000,'\n');
                fees[fi].pay(amt);
                cout << fixed << setprecision(2);
                cout << "  [OK] PKR " << amt << " recorded. Balance: PKR "
                     << fees[fi].getBalance() << "\n";
            }
            else if (ch == 2)
            {
                cout << "  FEE STATUS\n"; printLine();
                int sid = getInt("  Student ID: ", 1000, 99999);
                int fi  = findFee(sid);
                if (fi == -1) cout << "  [!] Not found.\n";
                else fees[fi].display();
            }
            else
            {
                // list every student who still owes money
                cout << "  DEFAULTERS\n"; printLine();
                bool found = false;
                cout << fixed << setprecision(2);
                for (int i = 0; i < feeCount; i++)
                {
                    if (fees[i].getBalance() > 0)
                    {
                        int si = findStu(fees[i].getSid());
                        string nm = (si != -1) ? students[si].getName() : "Unknown";
                        cout << "  [" << fees[i].getSid() << "] "
                             << left << setw(20) << nm
                             << "  PKR " << fees[i].getBalance() << "\n";
                        found = true;
                    }
                }
                if (!found) cout << "  All fees are clear!\n";
            }
            waitEnter();
        }
    }

    // -------------------------------------------------------
    // Complaint Management Menu
    // Options: File / View all / Update status
    // -------------------------------------------------------
    void complaintMenu()
    {
        while (true)
        {
            cls(); banner();
            cout << "  COMPLAINT MANAGEMENT\n"; printLine();
            cout << "  1. File Complaint\n"
                 << "  2. View All Complaints\n"
                 << "  3. Update Status\n"
                 << "  0. Back\n"; printLine();
            int ch = getInt("\n  Enter choice: ", 0, 3);
            if (ch == 0) return;

            cls(); banner();
            if (ch == 1)
            {
                cout << "  FILE COMPLAINT\n"; printLine();
                int sid = getInt("  Student ID        : ", 1000, 99999);
                if (findStu(sid) == -1) { cout<<"  [!] Student not found.\n"; waitEnter(); continue; }
                string desc;
                cout << "  Description       : "; getline(cin, desc);
                int d = getInt("  Day   (1-31)      : ", 1, 31);
                int m = getInt("  Month (1-12)      : ", 1, 12);
                int y = getInt("  Year              : ", 2000, 2100);
                Date dt(d, m, y);
                if (cmpCount == cmpCap) growComplaints();
                complaints[cmpCount++] = Complaint(nextCid++, sid, desc, dt);
                cout << "  [OK] Complaint filed (ID=" << nextCid-1 << ")\n";
            }
            else if (ch == 2)
            {
                cout << "  ALL COMPLAINTS\n";
                if (cmpCount == 0) cout << "  No complaints filed.\n";
                for (int i = 0; i < cmpCount; i++) complaints[i].display();
            }
            else
            {
                cout << "  UPDATE STATUS\n"; printLine();
                int id = getInt("  Complaint ID  : ", 1, 99999);
                bool found = false;
                for (int i = 0; i < cmpCount; i++)
                {
                    if (complaints[i].getId() == id)
                    {
                        cout << "  1=Pending  2=In Progress  3=Resolved\n";
                        int s = getInt("  New Status    : ", 1, 3);
                        complaints[i].updateStatus(s - 1);
                        cout << "  [OK] Status updated.\n";
                        found = true; break;
                    }
                }
                if (!found) cout << "  [!] Complaint not found.\n";
            }
            waitEnter();
        }
    }

    // -------------------------------------------------------
    // Reports - shows a summary of the entire hostel
    // -------------------------------------------------------
    void showReports()
    {
        cls(); banner();
        int avail = 0;
        double due = 0, paid = 0;
        for (int i = 0; i < roomCount; i++) if (rooms[i].isAvailable()) avail++;
        for (int i = 0; i < feeCount;  i++) { due += fees[i].getDue(); paid += fees[i].getPaid(); }

        printLine('=');
        cout << "  HOSTEL STATISTICS\n"; printLine('=');
        cout << "  Total Rooms       : " << Room::getTotal()           << "\n"
             << "  Available Rooms   : " << avail                       << "\n"
             << "  Occupied Rooms    : " << (Room::getTotal() - avail)  << "\n";
        printLine();
        cout << "  Total Students    : " << Student::getTotal()        << "\n";
        printLine();
        cout << fixed << setprecision(2);
        cout << "  Revenue Due (PKR) : " << due                         << "\n"
             << "  Collected   (PKR) : " << paid                        << "\n"
             << "  Pending     (PKR) : " << (due - paid)                << "\n";
        printLine();
        cout << "  Total Complaints  : " << Complaint::getTotal()       << "\n";
        printLine('=');
        waitEnter();
    }

public:
    // constructor sets up the hostel and allocates all dynamic arrays
    Hostel(const string &name)
        : hostelName(name), stuCount(0), stuCap(10),
          roomCount(0), roomCap(10), feeCount(0),
          cmpCount(0), cmpCap(10), nextSid(1001), nextCid(1)
    {
        students   = new Student[stuCap];
        rooms      = new Room[roomCap];
        fees       = new FeeRecord[stuCap];
        complaints = new Complaint[cmpCap];
        hostelCount++;

        // pre-load a few starter rooms so system is not empty at launch
        rooms[roomCount++] = Room(101, 1, "Single", 8000, true,  true);
        rooms[roomCount++] = Room(102, 1, "Double", 6000, false, true);
        rooms[roomCount++] = Room(201, 2, "Triple", 5000, true,  true);
        rooms[roomCount++] = Room(301, 3, "Single", 9000, true,  true);
    }

    // destructor frees every dynamically allocated array
    ~Hostel()
    {
        delete[] students;
        delete[] rooms;
        delete[] fees;
        delete[] complaints;
        hostelCount--;
    }

    static int getTotal() { return hostelCount; }

    // main menu loop - runs until user chooses exit
    void run()
    {
        while (true)
        {
            cls(); banner();
            cout << "  MAIN MENU\n"; printLine();
            cout << "  1. Student Management\n"
                 << "  2. Room Management\n"
                 << "  3. Room Allocation\n"
                 << "  4. Fee Management\n"
                 << "  5. Complaint Management\n"
                 << "  6. Reports & Statistics\n"
                 << "  0. Exit\n"; printLine();
            int ch = getInt("\n  Enter choice: ", 0, 6);
            switch (ch)
            {
                case 1: studentMenu();    break;
                case 2: roomMenu();       break;
                case 3: allocationMenu(); break;
                case 4: feeMenu();        break;
                case 5: complaintMenu();  break;
                case 6: showReports();    break;
                case 0: cout << "\n  Goodbye!\n\n"; return;
            }
        }
    }
};
int Hostel::hostelCount = 0;

// -----------------------------------------------------------
// main - creates the hostel on the heap, runs it, then deletes it
// -----------------------------------------------------------
int main()
{
    Hostel *hostel = new Hostel("Punjab University Boys Hostel");
    hostel->run();
    delete hostel;
    return 0;
}