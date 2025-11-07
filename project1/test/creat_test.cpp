/*
fceate错误
传入函数时传入的的链表副本，没有传入指针，无法修改原始链表结构：
    修改为传递参数为指针类型
忘记更新进程名-状态键值对，无法处理命名冲突的情况：
    每加入一个新的进程就更新map
*/

/*
frun错误
将ready状态的进程放入run队列中时，没有置next指针为空，导致队列交错
    修改更新代码
 */

#include<bits/stdc++.h>

using namespace std;

struct PCB{
    string pname;
    int ptime, priority, status; //status: 0-就绪；1-执行；3-阻塞
    PCB():next(nullptr){}
    PCB(string nm, int t, int pri)
        :pname(nm), ptime(t), priority(pri), status(0),next(nullptr){}
    PCB* next;
};
typedef PCB Pnode;
typedef PCB* PnodePtr;
map<string, int>allProcess; //存储已经存在的所有进程, 进程-队列号映射
                            //1—就绪队列；2-执行队列；3-阻塞队列

void showList(string s, PnodePtr head){
    cout << string(30, '-') << s << string(30,'-') << endl;
    PnodePtr now = head->next;

    if(!now) cout << "NULL\n";
    while(now){
        printf("进程名：%s | 进程优先级：%d | 进程运行时间：%d | 进程状态：%d\n", now->pname.c_str(), now->priority, now->ptime, now->status);
        now = now->next;
    }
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
                frun(ready, run, allProcess);
            }
        }
        
        cout << "Do you want to delete anthoer one(1:yes 0:no):\n";
        cin >> flag;
    }
}

int main(){
    PnodePtr readyQue, runningQue, blockQue;
    readyQue = new Pnode();
    runningQue = new Pnode();
    blockQue = new Pnode();

    int flag = 1;
    while(flag){
        fcreate(readyQue, allProcess);
        cout << "do you want to continue?(yes 1/ no 0)\n";
        cin >> flag;
    }
    showList("created ready queue", readyQue);

    flag = 1;
    while(flag){
        cout << string(80, '-') << endl;
        cout << "运行一个进程. " << endl;
        frun(readyQue, runningQue, allProcess);
        cout<< "continue? 1/0";
        cin >> flag;
    }

    showList("ready queue", readyQue);
    showList("running queue", runningQue);
    showList("block queue", blockQue);

    flag = 1;
    while(flag){
        fblock(readyQue, runningQue, blockQue, allProcess);
        cout << "do you want to continue?(yes 1/ no 0)\n";
        cin >> flag;
    }

    
    showList("ready queue", readyQue);
    showList("running queue", runningQue);
    showList("block queue", blockQue);
   
    fwakeup(readyQue, runningQue, blockQue, allProcess);

    showList("ready queue", readyQue);
    showList("running queue", runningQue);
    showList("block queue", blockQue);

    fdelete(readyQue, runningQue, blockQue, allProcess);
    
    showList("ready queue", readyQue);
    showList("running queue", runningQue);
    showList("block queue", blockQue);
    return 0;
}