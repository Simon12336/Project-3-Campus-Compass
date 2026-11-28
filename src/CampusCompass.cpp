#include "CampusCompass.h"

#include <string>

using namespace std;

CampusCompass::CampusCompass() {
    // initialize your object
}

bool CampusCompass::ParseCSV(const string &edges_filepath, const string &classes_filepath) {


    ifstream file(edges_filepath);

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




        getline(ss,sid_1,',');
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
        graph.addLocation(location_2,name_2);

       if (!graph.addEdge(location_1, location_2,time))
       {
           return false;
       }

    }

    ifstream file2(classes_filepath);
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

        ClassInfo new_class;
        new_class.locationID=location_id;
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
    if (students.find(student_id)==students.end())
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

    while (student != students.end())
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
    if (n<0 || locationIDs.size()!= static_cast<size_t>(n) *2)
        {
    return false;

    }

    for (size_t i=0; i<locationIDs.size();i+=2) //id one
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

    auto student = students.find(student_id);
    if (student==students.end())
    {
        return "";
    }
    auto student_residence= student->second.residentID;
    auto distances= graph.shortestDistances(student_residence);

    vector<string> sortedClasses=student->second.classCodes;
    sort(sortedClasses.begin(), sortedClasses.end());

    stringstream output;
    output << "Time For Shortest Edges: "
    << student->second.name << "\n";

    for (size_t i =0; i<sortedClasses.size(); i++)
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

bool CampusCompass::ParseCommand(const string &command) {
    // do whatever regex you need to parse validity
    // hint: return a boolean for validation when testing. For example:
    bool is_valid = true; // replace with your actual validity checking

    return is_valid;
}

