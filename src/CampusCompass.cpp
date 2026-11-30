#include "CampusCompass.h"

#include <string>

using namespace std;


CampusCompass::CampusCompass() {
}

bool CampusCompass::ParseCSV(const string &edges_filepath, const string &classes_filepath) {


    ifstream file(edges_filepath);  //Open edges CSV

    if (!file.is_open())
    {
        return false;
    }

    string line;
    getline(file,line);

    while (getline(file,line)) {
        if (line.empty())
            continue;

        stringstream ss(line);
        string sid_1, sid_2, sname_1, sname_2, stime;




        getline(ss,sid_1,',');  //read each line and gather data
        getline(ss,sid_2,',');
        getline(ss,sname_1,',');
        getline(ss,sname_2,',');
        getline(ss,stime);



        int location_1=stoi(sid_1);
        int location_2=stoi(sid_2);
        string name_1= sname_1;
        string name_2= sname_2;
        int time=stoi(stime);

        graph.addLocation(location_1,name_1);
        graph.addLocation(location_2,name_2);   //Add information into location maps

       if (!graph.addEdge(location_1, location_2,time))
       {
           return false;
       }

    }

    ifstream file2(classes_filepath); //Open classes CSV
    if (!file2.is_open())
    {
        return false;
    }
    string line2;
    getline(file2,line2);



    while (getline(file2,line2)) {

        if (line2.empty())
            continue;

        string sClass_code, sLid, sStart, sEnd;
        stringstream ss2(line2);

        getline(ss2,sClass_code,',' );
        getline(ss2,sLid,',' );
        getline(ss2, sStart,',');
        getline(ss2,sEnd);

        string class_code=sClass_code;
        int location_id= stoi(sLid);
        string start_time= sStart;
        string end_time= sEnd;

        if (!graph.hasLocation(location_id)) {
            return false;
        }

        ClassInfo new_class;
        new_class.locationID=location_id;  //put info into classes map
        new_class.start_time=start_time;
        new_class.end_time=end_time;

        classes[class_code]=new_class;

    }





    return true;


}
bool CampusCompass::insert(const string& name, const string& ufid,int residentID, size_t class_amount, const vector<string>& classeCodes )
{
    if (ufid.size()!=8)
    {

        return false;
    }
    for (size_t i=0; i<ufid.size(); i++) //Check name Validity
    {
        if (!((ufid[i]>='0'&& ufid[i]<='9')))
        {

            return false;
        }
    }

    if (students.find(ufid)!= students.end())//If the student ID is already in then invalid
    {
        return false;
    }
    if (name.empty())
    {
        return false;
    }
    for (size_t i=0; i<name.size(); i++) //Check name Validity
    {
        if (!((name[i]>='A'&& name[i]<='Z')|| (name[i]>='a'&& name[i]<='z') || name[i]==' '))
        {
            return false;
        }

    }
    if (!graph.hasLocation(residentID)) //Is resident ID inside the list of location IDs?
    {
        return false;
    }
    if (class_amount<1 || class_amount>6)  //more than one class taken, and less than 6 taken
    {
        return false;
    }
    if (classeCodes.size()!= class_amount) //if N!= to the classes to insert
    {
        return false;
    }

    for (size_t i=0; i<classeCodes.size();i++)//If class is not found in courses and also parses through the vector
    {
        if (classes.find(classeCodes[i])==classes.end())
        {
            return false;
        }
        if (classeCodes[i].size()!=7)
        {
            return false;
        }
        for (int c=0; c<7;c++) //parsing through every string in the vector
            if (c<3)
        {
            if ((classeCodes[i][c]<'A'|| classeCodes[i][c]>'Z'))
            {
                return false;
            }

        }
        else {
            if ((classeCodes[i][c]<'0'|| classeCodes[i][c]>'9'))
            {
                return false;
            }
        }


    }

    Student new_student;
    new_student.name=name;
    new_student.studentID=ufid;
    new_student.residentID=residentID;
    new_student.classCodes=classeCodes;

    students[ufid]= new_student;

    return true;
}
bool CampusCompass::remove(const string& student_id)
{
    if (students.find(student_id)==students.end())   //if student not found
    {
        return false;
    }
    students.erase(student_id);
    return true;
}

bool CampusCompass::dropClass(const string &student_id, const string &class_code)
{
    if (students.find(student_id)==students.end())
    {
        return false;
    }

    if (classes.find(class_code)==classes.end())
    {
        return false;
    }
    for (size_t i=0; i<students[student_id].classCodes.size(); i++)
    {
        if (students[student_id].classCodes[i]==class_code)
        {
            students[student_id].classCodes.erase(students[student_id].classCodes.begin()+i);
            if (students[student_id].classCodes.size()==0) //If no classes after delete than delte student
                students.erase(student_id);

            return true;
        }

    }



    return false;

}

bool CampusCompass::replaceClass(const string &student_id, const string &class_to_drop, const string &class_to_add)
{
    if (students.find(student_id)==students.end())
    {
        return false;
    }

    if (classes.find(class_to_drop)==classes.end())
    {
        return false;
    }
    if (classes.find(class_to_add)==classes.end())
    {
        return false;
    }
    for (size_t i=0; i<students[student_id].classCodes.size(); i++) //find duplicate classes
    {
        if(students[student_id].classCodes[i]==class_to_add)
        {
            return false;
        }
    }

    for (size_t i=0; i<students[student_id].classCodes.size(); i++)
    {

        if (students[student_id].classCodes[i]==class_to_drop)
        {
            students[student_id].classCodes[i]=class_to_add;
            return true;
        }

    }
    return false;
}

int CampusCompass::removeClass(const string &class_code) {
    if (classes.find(class_code)==classes.end())
    {
        return -1;
    }
    if (class_code.size()!=7)
    {
        return -1;
    }
    for (int c=0; c<3;c++)
    {
        if ((class_code[c]<'A'|| class_code[c]>'Z'))
        {

            return -1;
        }
    }
        for (int j=3; j<7;j++)
        {

                if ((class_code[j]<'0'|| class_code[j]>'9'))
                {
                    return -1;
                }

        }


    int count=0;

       auto student =students.begin();

    while (student != students.end()) //goes through all the students to check if they are enrolled in the newly deleted class
    {
        Student& curr_student = student->second;
        bool class_removed=false;

        for (size_t i=0; i<curr_student.classCodes.size();)
        {

            if (curr_student.classCodes[i]== class_code)
            {
                curr_student.classCodes.erase(curr_student.classCodes.begin()+i);
                class_removed=true;
            }

            else
                i++;
        }
        if (class_removed==true) {
            count++;
        }
        if (class_removed==true && curr_student.classCodes.empty())
        {
            student=students.erase(student);
        }
        else
            student++;
    }
    if (count==0)
    {
        return -1;
    }

    classes.erase(class_code);
    return count;

}

bool CampusCompass::toggleEdgesClosure(int n, const vector<int> &locationIDs)
{
    if (n<0 || locationIDs.size()!= static_cast<size_t>(n) *2)  //every edge needs two location ids
        {
    return false;

    }

    for (size_t i=0; i<locationIDs.size();i+=2) //skip by two due to iterating over edges
    {
        if (!graph.toggleEdge(locationIDs[i], locationIDs[i+1]))
        {
            return false;
        }




    }
    return true;


}

string CampusCompass::checkEdgeStatus(int id_1, int id_2)
{
   return graph.checkEdgeStatus(id_1, id_2);
}

bool CampusCompass::isConnected(int id_1, int id_2)
{
    return graph.isConnected(id_1,id_2);
}


string CampusCompass::printShortestEdges(const string &student_id)
{

    auto student = students.find(student_id); //find student
    if (student==students.end())
    {
        return "";
    }
    auto student_residence= student->second.residentID;
    auto paths= graph.shortestDistances(student_residence); //run dijkstras on student residence
    auto& distances = paths.distances;
    vector<string> sortedClasses=student->second.classCodes;
    sort(sortedClasses.begin(), sortedClasses.end());//sort classes alphabetically

    stringstream output;
    output << "Time For Shortest Edges: "
    << student->second.name << "\n";

    for (size_t i =0; i<sortedClasses.size(); i++) //loop through every class and print output
    {
        int curr_location_id=classes[sortedClasses[i]].locationID;
        int shortest_time=distances[curr_location_id];

        if (shortest_time==numeric_limits<int>::max())
        {
            shortest_time=-1;
        }
        output<< sortedClasses[i]<<": "<<shortest_time<<"\n";
    }
    return output.str();


}

string CampusCompass::printStudentZone(const string &student_id)
{
    auto student=students.find(student_id);
    if (student==students.end())
    {
        return "";
    }
    int residence=student->second.residentID;

    ShortestPathResult paths=graph.shortestDistances(residence);  //run dijkstras on student resident
    unordered_set<int> locationInZone;

    for (size_t i=0; i<student->second.classCodes.size();i++) //loop throuhg class and find class location, and reconstruct based on dijkstras
    {
        int classLocation=classes[student->second.classCodes[i]].locationID;
        vector<int> path = graph.reconstructPath(paths,residence,classLocation);

        for (int location: path)
        {
            locationInZone.insert(location);
        }
    }
    int total_cost=graph.minimumSpanningTree(locationInZone);  //use prims to find the minimum edge cost
    stringstream output;
    output << "Student Zone Cost For "
    << student->second.name << ": "
    <<total_cost;

    return output.str();
}



bool CampusCompass::ParseCommand(const string &command) {

    bool success=false;
    stringstream ss(command);
    string command_name;
    ss>>command_name;
    if (command_name=="insert") { //-----------------------------INSERT-------------------------
        string name;
        string ufid;
        int residenceid;
        int class_amount;
        if (!(ss>>quoted(name)>>ufid>>residenceid>>class_amount))
        {
            cout<<"unsuccessful"<<endl;
            return false;
        }

        if (class_amount<1 || class_amount>6) {
            cout<<"unsuccessful"<<endl;
            return false;
        }
        vector<string> class_codes;

        for (int i=0; i<class_amount; i++)
        {
            string class_code;
            if (!(ss>>class_code)) {
                cout<<"unsuccessful"<<endl;
                return false;
            }

            class_codes.push_back(class_code);
        }

        string extra;
        if (ss>>extra) {
            cout<<"unsuccessful"<<endl;
            return false;
        }

        success=insert(name, ufid,residenceid,class_amount,class_codes);

        if (success==true) {
            cout<<"successful"<<endl;

        }
        else
        {
            cout<<"unsuccessful"<<endl;
        }
        return success;
    }

    if (command_name=="remove")  //------------------------------------REMOVE

    {
        string  ufid;
        if (!(ss>>ufid))
        {
            cout<<"unsuccessful"<<endl;
            return false;
        }

        if (ufid.size()!= 8) {
            cout<<"unsuccessful"<<endl;
            return false;
        }
        for (char c:ufid) {
            if (c<'0'||c>'9')
            {
                cout<<"unsuccessful"<<endl;
                return false;
            }
        }
        string extra;
        if (ss>>extra) {  //if any text after the ufid, it is false
            cout<<"unsuccessful"<<endl;
            return false;
        }

        success=remove(ufid);

        if (success==true) {
            cout<<"successful"<<endl;

        }
        else {
            cout<<"unsuccessful"<<endl;

        }
        return success;
    }

    if (command_name=="dropClass")//--------------------------------------DROPCLASS
    {
        string ufid;
        string class_code;

        if (!(ss>>ufid>>class_code))
        {
            cout<<"unsuccessful"<<endl;
            return false;
        }
        if (ufid.size()!= 8) {
            cout<<"unsuccessful"<<endl;
            return false;
        }
        for (char c:ufid) {
            if (c<'0'||c>'9')
            {
                cout<<"unsuccessful"<<endl;
                return false;
            }
        }
        string extra;
        if (ss>>extra) {  //if any text after the ufid, it is false
            cout<<"unsuccessful"<<endl;
            return false;
        }


        success=dropClass(ufid,class_code);

        if (success==true)
            cout<<"successful"<<endl;
        else
            cout<<"unsuccessful"<<endl;

        return success;
    }

    if (command_name=="replaceClass")//------------------------------------REPLACE CLASS
    {
        string ufid;
        string class_1;
        string class_2;

        if (!(ss>>ufid>>class_1>>class_2))
        {
            cout<<"unsuccessful"<<endl;
            return false;
        }
        if (ufid.size()!= 8) {
            cout<<"unsuccessful"<<endl;
            return false;
        }
        for (char c:ufid) {
            if (c<'0'||c>'9')
            {
                cout<<"unsuccessful"<<endl;
                return false;
            }
        }
        string extra;
        if (ss>>extra) {  //if any text after the ufid, it is false
            cout<<"unsuccessful"<<endl;
            return false;
        }

        success=replaceClass(ufid,class_1,class_2);

        if (success==true)
            cout<<"successful"<<endl;
        else
            cout<<"unsuccessful"<<endl;

        return success;

    }

    if (command_name=="removeClass") {//-------------------------------REMOVE CLASS
        string classCode;
        if (!(ss>>classCode)) {
            cout<<"unsuccessful"<<endl;
            return false;
        }

        string extra;
        if (ss>>extra) {
            cout<<"unsuccessful"<<endl;
            return false;

        }

        int successful_number;

        successful_number=removeClass(classCode);

        if (successful_number==-1) {
            cout<<"unsuccessful"<<endl;
            success=false;

        }

        if (successful_number>=0) {
            cout<<successful_number<<endl;
            success=true;
        }
        return success;
    }

    if (command_name=="toggleEdgesClosure")//-------------------------TOGGLE EDGES CLOSURE
    {
        int edge_count;


        if (!(ss>>edge_count))
        {
            cout<<"unsuccessful"<<endl;
            return false;
        }

        if (edge_count<0) {
            cout<<"unsuccessful"<<endl;
            return false;
        }
        vector<int> locationIDs;
        for (int i=0;i< edge_count*2;i++)
        {

            int locationID;
            if (!(ss>>locationID)) {
                cout<<"unsuccessful"<<endl;
                return false;
            }
            locationIDs.push_back(locationID);


        }
        string extra;
        if (ss>>extra) {
            cout<<"unsuccessful"<<endl;
            return false;

        }
        success=toggleEdgesClosure(edge_count, locationIDs);


        if (success==true) {
            cout<<"successful"<<endl;

        }
        else
            cout<<"unsuccessful"<<endl;

        return success;


    }

    if (command_name=="checkEdgeStatus")//------------------------CHECK EDGE STATUS
    {
        int id_1;
        int id_2;

        if (!(ss>>id_1>>id_2))
        {
            cout<<"unsuccessful"<<endl;
            return false;
        }
        string extra;
        if (ss>>extra) {
            cout<<"unsuccessful"<<endl;
            return false;
        }

        string success_string= checkEdgeStatus(id_1, id_2);

        if (success_string=="open") {
            cout<<"open"<<endl;
        }
        else if (success_string=="closed")
        {
            cout<<"closed"<<endl;
        }
        else {
            cout<<"DNE"<<endl;
        }
        success=true;

        return success;

    }

    if (command_name=="isConnected") {  //-----------------------------IS CONNECTED

        int id_1;
        int id_2;

        if (!(ss>>id_1>>id_2))
        {
            cout<<"unsuccessful"<<endl;
            return false;

        }
        string extra;
        if ((ss>>extra)) {
            cout<<"unsuccessful"<<endl;
            return false;
        }

        success= isConnected(id_1, id_2);
        if (success==true) {
            cout<<"successful"<<endl;

        }
        else
            cout<<"unsuccessful"<<endl;

        return success;

    }

    if (command_name=="printShortestEdges") //---------------------PRINT SHORTEST EDGE
    {
        string ufid;

    if (!(ss>>ufid))
        {
            cout<<"unsuccessful"<<endl;
            return false;

        }
    if (ufid.size()!=8) {
        cout<<"unsuccessful"<<endl;
        return false;
    }
        for (char c: ufid) {
            if (c<'0'|| c>'9') {
                cout<<"unsuccessful"<<endl;
                return false;
            }
        }


        string extra;
        if (ss>>extra) {
            cout<<"unsuccessful"<<endl;
            return false;
        }

    string success_string= printShortestEdges(ufid);

        if (success_string.empty()) {
            cout<<"unsuccessful"<<endl;
            return false;
        }
        cout<<success_string;

        return true;





    }


    if (command_name=="printStudentZone") { //------------------PRINT STUDENT ZONE
        string ufid;
        if (!(ss>>ufid)) {
            cout<<"unsuccessful"<<endl;
            return false;
        }

        if (ufid.size()!=8) {
            cout<<"unsuccessful"<<endl;
            return false;
        }
        for (char c: ufid) {
            if (c<'0'||c>'9') {
                cout<<"unsuccessful"<<endl;
                return false;

            }
        }

        string extra;
        if (ss>>extra) {
            cout<<"unsuccessful"<<endl;
            return false;
        }

        string success_string=printStudentZone(ufid);

        if (success_string.empty()) {
            cout<<"unsuccessful"<<endl;
            return false;
        }

        cout<<success_string<<endl;
        return true;




    }
    if (command_name=="verifySchedule")
    {
        string ufid;

        if (!(ss>>ufid)) {
            cout<<"unsuccessful"<<endl;
            return false;
        }

        if (ufid.size()!=8) {
            cout<<"unsuccessful"<<endl;
            return false;
        }
        for (char c: ufid) {
            if (c<'0'||c>'9') {
                cout<<"unsuccessful"<<endl;
                return false;

            }
        }

        string extra;
        if (ss>>extra) {
            cout<<"unsuccessful"<<endl;
            return false;
        }

        string success_string= verifySchedule(ufid);

        if (success_string.empty()) {
            cout<<"unsuccessful"<<endl;
            return false;
        }

            cout<<success_string;
            return true;
    }



    cout<<"unsuccessful"<<endl;
    return false;
}

int CampusCompass::time_to_minutes(const string &time)
{
    size_t colon=time.find(':');
    int hours = stoi(time.substr(0,colon)); //hours is before the colon
    int minutes= stoi(time.substr(colon+1));  //minutes is after the colon
    return hours*60+ minutes;

}
string CampusCompass::verifySchedule(const string & student_id)
{
    auto student= students.find(student_id);

    if (student== students.end()) {
        return "";
    }

    if (student-> second.classCodes.size()<=1) {
        return "";
    }

    vector<string> sortedClasses= student->second.classCodes;
    sort(sortedClasses.begin(),sortedClasses.end(),  //sort classes by time
        [this](const string& class_1, const string& class_2) {
            int time_1=time_to_minutes(classes.at(class_1).start_time);
            int time_2= time_to_minutes(classes.at(class_2).start_time);

            return time_1<time_2;
        }
        );

    stringstream output;
    output<<"Schedule Check for "<<student-> second.name<< ":\n";

    for (size_t i=0; i+1<sortedClasses.size();i++)
    {
       const ClassInfo& current = classes.at(sortedClasses[i]);
       const ClassInfo& next= classes.at(sortedClasses[i+1]);

        int time_gap= time_to_minutes(next.start_time)- time_to_minutes(current.end_time); //calculates time to get from one class to another

        ShortestPathResult path= graph.shortestDistances(current.locationID); //dijkstra's algorithm to get the shortest time

        auto distance= path.distances.find(next.locationID);

        bool reachable=false;
        if (distance != path.distances.end() && distance->second != numeric_limits<int>::max() ) //if the shortest path is less than avalible time then true
        {
            reachable=true;
        }
        else
            reachable =false;

        if (reachable==true && time_gap>= distance->second)
        {
            output<<sortedClasses[i]<<" - "<< sortedClasses[i+1]<<": successful\n";
        }
        else {
            output<< sortedClasses[i]<<" - "<< sortedClasses[i+1]<<": unsuccessful\n";
        }

    }


    return output.str();
}
