#include<stdio.h>
#include<iostream>
using namespace std;
// 该文件储存单链表的构成和一些基本操作


//用结构体定义节点Node
template<typename DataType>
struct Node
{
    DataType data;//数据域
    Node<DataType>*next;//指针域
};

//定义LinkList类
template<typename DataType>
class LinkList
{
    public:
    LinkList();//无参构造函数，建立只有头结点的空链表
    LinkList(DataType a[],int n);//有参构造函数，建立有n个元素的单链表
    ~LinkList();//析构函数，销毁单链表。
    int Length();//求单链表的长度
    int Empety();//判空操作
    DataType Get(int i);//按位查找。查找第i个结点的元素值
    int Locate(DataType x);//按值查找。查找值为x的元素序号
    void Insert(int i,DataType x);//插入操作，第i个位置插入值为x的结点
    DataType Delete(int i);//删除操作，删除第i个结点
    void PrintList();//遍历操作，按序号依次输出各元素

    private:
    Node<DataType>*first;//单链表的头指针
};

//单链表类LinkList的无参构造函数
template<typename DataType>
LinkList<DataType>::LinkList() //类外定义成员函数需要加上作用域解析符::，如void Student::getName(){}
{
    first = new Node<DataType>;//生成头结点
    first->next = nullptr;//头结点的指针域置空
}

//由于模板比较抽象，可以看下面当指定类型为int时，构造参数的模样。
//LinkList<int> intList;
//LinkList_int::LinkList_int()
// {
//    first = new Node_int;
//    first->next = nullptr;
//}

//判空操作
template<typename DataType>
int LinkList<DataType>::Empety()
{
    if(first->next==nullptr)//条件：头节点的下一个节点不为空
        return 1;
    else
        return 0;
}

//打印链表，遍历操作
template<typename DataType>
void LinkList<DataType>::PrintList()
 {
  Node<DataType> *p = first->next; //初始化工作指针p，令p指向头节点的下一个节点，即首元结点。可将p看作一个“抓手”，
  while(p!=nullptr)
    {
    cout<<p->data<<" ";
    p=p->next;//*核心步骤：指针p后移
    }
 }

 //求表长。注意，头结点不算入长度。
 template<typename DataType>
 int LinkList<DataType>::Length()
 {
   Node<DataType> *p = first->next;//初始化工作指针p
   int count = 0;
   while(p!=nullptr){
     count++;//能进入循环，代表p所指非空,即至少有一个元素，计数器+1.
     p=p->next;
     }
     return count;
 }

 //按位查找。输入序号i，返回第i个元素值。
 //基础版本，无法处理i<1的非法输入。可再添加验证输入合法性的代码。
 template<typename DataType>
 DataType LinkList<DataType>::Get(int i)
 {
   Node<DataType> *p = first->next;
   int pos = 1;//记录p指向第几个元素
  //循环条件解读:p=nullptr时，代表已经遍历完链表，退出循环。pos=i时，代表p到指定位置了，停止循环。
   while(p!=nullptr && pos<i)
   {
     p=p->next;
     pos++;
   }
   //异常情况处理
   //跳出循环到这里时，要么p==nullptr，要么count=i。
   //前者表示遍历完仍未找到元素，可能给定位置超出了链表长度。
   //后者表示达到指定位置i，返回当前指针所指节点的数据域。return p->data;
   if(p==nullptr) throw "查找位置错误";
   else return p->data;
 }

 //按值查找。给定一个值，返回相匹配的第一个序号。
 template<typename DataType>
 int LinkList<DataType>::Locate(DataType x){
   Node<DataType> *p = first->next;
   int pos                                                                                                                                                                                                                                                                                                                                                                                                                      = 1;
   while(p!=nullptr){
     if(p->data==x)
       return pos;

     p=p->next;//当前指针所指节点的元素值与给定x不匹配，p后移。
     pos++;
   }
   return 0;
 }

 //插入操作。将值x插入到第i个结点处。
 //复杂度为O(n)
template<typename DataType>
void LinkList<DataType>::Insert(int i,DataType x)
{
  Node<DataType>*p=first;//工作指针p初始化
  int count=0;
  while(p!=nullptr && count<i-1)//查找第i–1个结点
  {
    p=p->next;//工作指针p后移
    count++;
  }
  if(p==nullptr)throw"位置";//没有找到第i–1个结点
  else{
    Node<DataType>*s=new Node<DataType>;
    s->data=x;//如果Node中定义了含参构造函数，两行可以简化为Node<DataType>*s  =new Node<DataType>(x)
    s->next=p->next;p->next=s;//将结点s插入到结点p之后
  }
}

//构造函数：建表——头插法
//头插法建立的链表顺序和数组相反。每次将新结点在头结点之后插入。
//头插法用于栈的实现
template<typename DataType>
LinkList<DataType>::LinkList(DataType a[],int n)//参数为一个数组，n为建立的表长
{
  //初始化一个空链表
  first=new Node<DataType>;//建立一个结点作为头结点，用first作为头指针指向头结点
  first->next=nullptr;

  for(int i=0;i<n;i++)//n个元素，所以重复n次
  {
    Node<DataType>*s=new Node<DataType>;//新建结点储存元素x
    s->data=a[i];//x储存到结点s数据域中
    s->next=first->next; first->next=s;//将结点s插入到头结点之后
  }
}

//建表——尾插法
//尾插法建立的链表顺序和数组顺序相同。每次将新节点插在尾结点之后，并且更新尾指针。
//尾插法用于队列的实现
//注：s在单次循环后就被销毁，没事吗？
//答：s的意义只是作为一个“把手”，将新节点“链接”到尾节点上，当完成这个工作后，指针s就可以消失了。
template<typename DataType>
LinkList<DataType>::LinkList(DataType a[],int n)
{
  first = new Node<DataType>;//生成头结点
  Node<DataType> *tail=first;//尾指针初始化
  for(int i=0;i<n;i++)
  {
    Node<DataType>*s = new Node<DataType>;//新建结点储存元素x
    s->data=a[i];//x储存到结点s数据域中

    tail->next=s;//将结点s插入到终端结点之后
    tail=s;//更新尾指针
  }
  tail->next=nullptr;//单链表建立完毕，将尾结点的指针域置空
}

//析构函数：销毁链表
template<typename DataType>
LinkList<DataType>::~LinkList(){
  Node<DataType> *p=first;//创建工作指针p用于清除结点，p初始位置和first一同指向头结点
  while(first!=nullptr){
    first=first->next;//头指针后移
    delete p;//工作指针进行删除
    p=first;//工作指针后移
  }
}

/*删除操作
设待删除结点位置为i，结点称为ai，前驱节点为ai-1，后继节点为ai+1。
prev:对应书中的p。指向ai-1。
curr:对应书中的q。指向ai，用来提取待删除结点的数据，并且删掉待删结点。（删除是通过delete操作符，释放curr所指向的内存块完成的）
 */
template<typename DataType>
DataType LinkList<DataType>::Delete(int i)
{
  Node<DataType> *prev=first;//初始化prev指针，先与first一同指向头结点
  int count=1; //计数器，用于控制循环次数

  //该循环用于移动prev到ai-1的位置上。总会循环i-1次
  while(prev!=nullptr && count<i)//
    {
    prev=prev->next;
    count++;
    }

   //判断：若prev的后继结点为空，甚至prev本身就指向空结点时，后继结点即待删除结点不存在，抛出异常
    if(prev == nullptr || prev->next == nullptr)
    {
      throw "删除位置有误";
    }
    else
    {
      Node<DataType> *curr = prev->next;//创建curr指针，天生就在prev后面，指向待删除结点
      DataType x=curr->data;//将待删结点的数据提取到变量x
      prev->next=curr->next;//将ai+1结点 链到 ai-1结点上，无论待删结点后面有没有节点都能正确处理。
      delete curr;//释放curr所指向的内存，即“删除”待删结点ai
      return x;//返回所删除结点的数据
    }
}
