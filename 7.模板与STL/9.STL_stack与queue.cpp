/**
【std::stack】
定义：后进先出（LIFO）的容器适配器，只暴露栈顶操作。
作用：撤销操作、括号匹配、深度优先搜索等「后入先出」场景。
注意事项：
1. 不提供迭代器，只能 top() / push() / pop()；
2. 对空栈调用 top() 或 pop() 是未定义行为，需先 empty() 判断。

【std::queue】
定义：先进先出（FIFO）的容器适配器，队尾入、队头出。
作用：排队任务、广度优先搜索等「先入先出」场景。
注意事项：
1. 不提供迭代器，只能用 front() / back() 访问端点；
2. 空队列调用 front() 或 pop() 是未定义行为。

【std::priority_queue】
定义：按优先级出队的容器适配器，默认用堆实现，队首始终为最大元素。
作用：任务调度、Top-K、合并有序序列等需要动态取最值的场景。
注意事项：
1. 同样没有迭代器，只能通过 top() 查看队首；
2. 三者默认底层容器是 deque，stack 可指定 vector、queue 可指定 list。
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
