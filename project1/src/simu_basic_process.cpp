/*
模拟进程创建，唤醒，终止，阻塞原语
数据结构：PCB,就绪队列，阻塞队列
*/

#include<bits/stdc++.h>

using namespace std;

struct PCB{
    string pname;
    int ptime, priority, status; //status: 0-就绪；1-执行；2-阻塞
    PCB():next(nullptr){}
    PCB(string nm, int t, int pri)
        :pname(nm), ptime(t), priority(pri), status(0),next(nullptr){}
    PCB* next;
};
typedef PCB Pnode;
typedef PCB* PnodePtr;
map<string, int>allProcess; //存储已经存在的所有进程, 进程-队列号映射
                            //1—就绪队列；2-执行队列；3-阻塞队列

void fcreate(PnodePtr ready, map<string, int>&allProcess);
void frun(PnodePtr ready, PnodePtr run, map<string, int>&allProcess);
void fblock(PnodePtr ready, PnodePtr run, PnodePtr block, map<string, int>&allProcess);
void fwakeup(PnodePtr ready, PnodePtr run, PnodePtr block, map<string, int>&allProcess);
void fdelete(PnodePtr ready, PnodePtr run, PnodePtr block,map<string, int>&allProcess);
void fshow(PnodePtr ready, PnodePtr run, PnodePtr block);
void showList(string s, PnodePtr node);
//链表操作
void Pinsert(PnodePtr queue, PnodePtr process);
PnodePtr findAndDelete(PnodePtr queue, string name);
int main(){
    //三个队列均为带头结点的空链表,默认构造器中已自动定义
    PnodePtr readyQue, runningQue, blockQue;
    readyQue = new Pnode();
    runningQue = new Pnode();
    blockQue = new Pnode();

    int op;
    int flag = 1;
    
    while(flag){
        printf("\t\t\t**********Main Menu*************\n");
        printf("\t\t\t**********1----create***********\n");
        printf("\t\t\t**********2----run**************\n");
        printf("\t\t\t**********3----block************\n");
        printf("\t\t\t**********4----wakeup***********\n");
        printf("\t\t\t**********5----delete***********\n");
        printf("\t\t\t**********6----show*************\n");
        printf("\t\t\t**********0----exit*************\n");
        printf("\t\t\t********************************\n");
        printf("input your choice(0-5):");
        cin >> op;

        switch(op){ 
            case 1: fcreate(readyQue, allProcess); break;
            case 2: frun(readyQue,runningQue, allProcess); break;
            case 3: fblock(readyQue,runningQue,blockQue, allProcess); break;
            case 4: fwakeup(readyQue,runningQue,blockQue, allProcess); break;
            case 5: fdelete(readyQue,runningQue,blockQue, allProcess); break;
            case 6: fshow(readyQue,runningQue,blockQue); break;
            case 0: flag=0; break;
            default: printf("input error!"); break;
        }
    }
    return 0;
}
void fcreate(PnodePtr ready, map<string, int>&allProcess){
    int num;
    cout << "How many process you want to create?\n";
    cin >> num;

    for(int i = 1; i <= num; i++){
        string name;
        int time,pri;
        cout << "请输入第"<< i << "个进程名：\n";
        cin >> name;
        while(allProcess.find(name) != allProcess.end()){
            cout << "重名！请重新输入进程名：\n";
            cin >> name;
        }

        cout << "请输入进程的运行时间和优先级：\n";
        cin >> time >> pri;

        PnodePtr newP = new PCB(name, time, pri);
        allProcess[name] = newP->status + 1;

        Pinsert(ready, newP);
    }
}

void showList(string s, PnodePtr head){
    cout << string(30, '-') << s << string(30,'-') << endl;
    PnodePtr now = head->next;

    if(!now) cout << "NULL\n";
    while(now){
        printf("进程名：%s | 进程优先级：%d | 进程运行时间：%d | 进程状态：%d\n", now->pname.c_str(), now->priority, now->ptime, now->status);
        now = now->next;
    }
}

void frun(PnodePtr ready, PnodePtr run, map<string, int>&allProcess){
    if(ready->next){
        PnodePtr now = ready->next;
        ready->next = now->next;   //更新就绪队列
        now->next = nullptr;        //更新指针
        Pinsert(run, now);          //更新运行队列
        now->status = 1; //更新状态
        allProcess[now->pname] = now->status + 1;

        //打印进程内容
        printf("进程名：%s | 进程优先级：%d | 进程运行时间：%d | 进程状态：%d\n", now->pname.c_str(), now->priority, now->ptime, now->status);

    }else{
        printf("就绪队列为空，不能调度！\n");
    }
}

void fblock(PnodePtr ready, PnodePtr run, PnodePtr block, map<string, int>&allProcess){
    string name;
    cout << "请输入需要阻塞的进程名称\n";
    cin >> name;

    PnodePtr process = findAndDelete(run, name);
    while(!process){
        cout << "执行队列中不存在该进程， 请重新输入进程名\n";
        cin >> name;
        process = findAndDelete(run, name);
    }
    cout << "阻塞进程信息：\n";
    printf("进程名：%s | 进程优先级：%d | 进程运行时间：%d | 进程状态：%d\n", process->pname.c_str(), process->priority, process->ptime, process->status);

    process->status = 2;
    allProcess[process->pname] = process->status + 1;
    Pinsert(block, process);

    cout << "运行新的进程：\n";
    frun(ready, run, allProcess);

}

void fwakeup(PnodePtr ready, PnodePtr run, PnodePtr block, map<string, int>&allProcess){
    int flag = 1;
    while(flag){
        string name;
        cout << "输入要唤醒的进程姓名：\n";
        cin >> name;

        PnodePtr process = findAndDelete(block, name);
        if(process){
            process->status = 0;
            allProcess[process->pname] = process->status + 1;
            Pinsert(ready, process);

            if(!run->next){
                cout << "执行队列为空， 可直接执行唤醒进程:\n";
                frun(ready, run, allProcess);
            }
        }else{
            cout << "阻塞队列中没有该进程\n";
        }

        cout << "Do you want to wakeup anthoer one(1:yes 0:no):\n";
        cin >> flag;
    }
}

void fdelete(PnodePtr ready, PnodePtr run, PnodePtr block, map<string, int>&allProcess){
    int flag = 1;
    while(flag){
        string name;
        cout << "输入要撤销的进程姓名：\n";
        cin >> name;

        PnodePtr queue = nullptr;
        PnodePtr process; 
        switch(allProcess[name]){
            case 1:
                queue = ready;
                break;
            case 2:
                queue = run;
                break;
            case 3:
                queue = block;
                break;
            default:
                cout << "内存中没有该进程。\n";
                break;
        }
        if(queue){
            process = findAndDelete(queue, name);
            allProcess.erase(process->pname);
            delete process;

            if(!run->next){
                cout << "运行队列为空，调度就绪队列的进程：\n";
                frun(ready, run, allProcess);
            }
        }
        
        cout << "Do you want to delete anthoer one(1:yes 0:no):\n";
        cin >> flag;
    }
}

void fshow(PnodePtr ready, PnodePtr run, PnodePtr block){
    showList("ready queue", ready);
    showList("running queue", run);
    showList("block queue", block);
}

PnodePtr findAndDelete(PnodePtr queue, string name){
    PnodePtr now, pre;
    now = queue->next;
    pre = queue;

    while(now){
        if(now->pname == name){
            break;
        }
        pre = now;
        now = now->next;
    }

    if(now){
        pre->next = now->next;
        now->next = nullptr;
        return now;
    }else{
        // cout << "进程不存在该队列中, 请检查输入\n";
        return nullptr;
    }
}

void Pinsert(PnodePtr queue, PnodePtr process){
    PnodePtr now = queue->next;
    PnodePtr pre = queue;
    while(now){
        pre = now;
        now = now->next;
    }

    pre->next = process;
}


















