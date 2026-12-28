/**
【STL：stack 与 queue】
定义：stack 是后进先出（LIFO）的容器适配器；queue 是先进先出（FIFO）的容器适配器；priority_queue 按优先级出队。
作用：stack 用于撤销操作、括号匹配、深度优先搜索；queue 用于排队任务、广度优先搜索；priority_queue 用于堆/调度。
注意事项：容器适配器不提供迭代器，不能遍历中间元素，只能 top/front/back 访问端点；
          对空容器调用 top()、pop() 是未定义行为，操作前必须用 empty() 判断；
          默认底层容器是 deque，也可指定 vector（stack）或 list。
*/
#include <iostream>
#include <stack>
#include <queue>
using namespace std;

int main()
{
    stack<int> st;
    st.push(10);
    st.push(20);
    st.push(30);
    cout << "栈顶 = " << st.top() << endl;
    st.pop();
    cout << "弹出一次后栈顶 = " << st.top() << "，剩余 " << st.size() << " 个" << endl;

    queue<string> q;
    q.push("第1位");
    q.push("第2位");
    q.push("第3位");
    cout << "队首 = " << q.front() << "，队尾 = " << q.back() << endl;
    q.pop();
    cout << "服务完一位后队首 = " << q.front() << endl;

    priority_queue<int> pq; // 默认大顶堆，最大元素优先出队
    pq.push(3);
    pq.push(9);
    pq.push(1);
    cout << "优先级最高 = " << pq.top() << endl;
    pq.pop();
    cout << "弹出后 = " << pq.top() << endl;

    return 0;
}
