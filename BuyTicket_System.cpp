#include <iostream>
#include <string>
#include <limits>
#include <ctime>
#include <vector>
using namespace std;

// ================== 全局常量 ==================
const int TICKET_STANDARD = 1;       // 标准票
const int TICKET_CHILD = 2;          // 儿童票
const int TICKET_ELDER = 3;          // 老年票
const int TICKET_DISABLED = 4;       // 残障票
const int TICKET_BABY = 5;           // 婴幼儿票

const int ONE_DAY = 1;               // 一日票
const int TWO_DAY = 2;               // 二日票
const int names[] = {0,1,2,3,4,5,6}; // 用于存储星期几的索引，0=周日，1=周一，2=周二，3=周三，4=周四，5=周五，6=周六

// ================== 函数声明 ==================
int checkDay(int year, int month, int day);

int calculateAge(int birthYear, int birthMonth, int birthDay,
                 int visitYear, int visitMonth, int visitDay);

string getDayType(int year, int month, int day);

string getTicketType(int age, bool hasDisability);

double getPrice(string ticketName, string dayType, int ticketDays);

void queryTicketPrice();

void buyTicket();

void showMenu();

void runSystem();

// ================== 主函数 ==================
/**
 * 函数名：main
 * 功能：程序入口，调用 runSystem() 启动整个票务系统
 * 参数：无
 * 返回值：0 表示程序正常结束
 * 作者：D
 * 日期：2026-10-16
 */
int main()
{
    runSystem();
    return 0;
}

// ================== 函数实现 ==================

// ---------- 日期校验 ----------
/**
 * 函数名：checkDay
 * 功能：判断日期是否正确
 * 参数：
 *   year：年份
 *   month：月份
 *   day：日期
 * 返回值：1 表示日期合法，0 表示日期非法
 * 作者：沈家宜
 * 日期：2026-10-16
 */
int checkDay(int year, int month, int day)
{
    if (month < 1 || month > 12)   // 月份小于1或者大于12，无效
    {
        cout << "无效日期！请重新输入正常日期" << endl;
        return 0;  // 直接退出函数
    }

    int maxDay;  // 保存该月份最大天数，用于日期校验

    // 判断当月最大天数
    if (month == 2)
    {
        // 闰年判断：能被4整除但不能被100整除，或者能被400整除
        if ((year % 100 != 0 && year % 4 == 0) || (year % 400 == 0))
        {
            maxDay = 29;
        }
        else
        {
            maxDay = 28;
        }
    }
    else if (month == 4 || month == 6 || month == 9 || month == 11)
    {
        maxDay = 30;
    }
    else
    {
        maxDay = 31;
    }

    // 判断日期是否超出当月最大天数，或者day小于1
    if (day < 1 || day > maxDay)
    {
        cout << "无效日期！请重新输入正常日期" << endl;
        return 0;
    }

    return 1;
}


// ----------年龄计算 ----------
/**
 * 函数名：calculateAge
 * 功能：根据出生日期和入园日期计算游园当日年龄
 * 参数：
 *   birthYear, birthMonth, birthDay：出生日期
 *   visitYear, visitMonth, visitDay：入园日期
 * 返回值：游园当日年龄
 * 作者：徐雅蓉
 * 日期：2026-10-16
 */
int calculateAge(int birthYear, int birthMonth, int birthDay,
                 int visitYear, int visitMonth, int visitDay)
{
    int age = visitYear - birthYear;

    // 如果入园月份小于出生月份，或者月份相同但入园日小于出生日，说明生日还没过
    if (visitMonth < birthMonth ||
        (visitMonth == birthMonth && visitDay < birthDay))
    {
        age--;
    }

    return age;
}


// ---------- 日期类型判断 ----------
/**
 * 函数名：getDayType
 * 功能：根据输入的年月日，判断该日期属于哪一种日期类型，增加日期合法性校验
 * 参数：
 *   year, month, day：待判断的日期（年、月、日）
 * 返回值：字符串，"特别高峰日" / "特殊常规日/高峰日" / "常规日"；非法返回"日期非法"
 * 作者：白睿昕
 * 日期：2025-10-14
 */
string getDayType(int year, int month, int day)
{
    //周末计算
    tm t = {};
    t.tm_year = year - 1900;   // 相对 1900 年
    t.tm_mon  = month - 1;      // 0~11
    t.tm_mday = day;
    t.tm_hour = 12;         // 用中午避免时区/夏令时边界问题
    mktime(&t);             // 规范化并计算
    int dayName = names[t.tm_wday];  // tm_wday: 0=周日
    // 步骤1：判断特别高峰日：10月1日 ~ 10月7日
    if (month == 10 && day >= 1 && day <= 7)
    {
        return "特别高峰日";
    }
    // 步骤2：判断7、8月暑假，归为特殊常规日/高峰日
    if (month == 7 || month == 8)
    {
        return "特殊常规日/高峰日";
    }
    // 步骤3：周末，归为特殊常规日/高峰日

    if (dayName == 0 || dayName == 6)
    {
        return "特殊常规日/高峰日";
    }
    // 步骤4：其余全部为常规日
    return "常规日";
}


// ---------- 票种判断 ----------
/**
 * 函数名：getTicketType
 * 功能：根据游园当日年龄、是否持有残障证明，得到对应票种名称，增加年龄合法性校验
 * 参数：
 *   age：游园当天的年龄
 *   hasDisability：bool类型，true代表有残障证明，false无
 * 返回值：票种名字符串：残障票 / 婴幼儿票 / 儿童票 / 老年票 / 标准票；非法返回"年龄非法"
 * 作者：白睿昕
 * 日期：2025-10-14
 */
string getTicketType(int age, bool hasDisability)
{
    // 步骤1：年龄小于3岁：婴幼儿票
    if (age < 3)
    {
        return "婴幼儿票";
    }
    // 步骤2：3~11岁（包含边界）：儿童票
    if (age >= 3 && age <= 11)
    {
        return "儿童票";
    }
    // 步骤3：大于等于60岁：老年票
    if (age >= 60)
    {
        return "老年票";
    }
    // 步骤4：有残障证明：残障票
    if (hasDisability == true)
    {
        return "残障票";
    }
    // 步骤5：其余情况：标准票
    return "标准票";
}


// ---------- 价格计算 ----------
/**
 * 函数名：getPrice
 * 功能：根据票种、日期类型、一日票/二日票返回单价。
 * 参数：
 * string ticketName:票种名称（如"标准票"）
 * string dayType:日期类型（"常规日"/"特殊常规日/高峰日"/"特别高峰日"）
 * int ticketDays:门票类型
 * 返回值：单价
 * 作者：沈家宜
 * 日期：2026-10-14
 */
double getPrice(string ticketName, string dayType, int ticketDays)
{
    double basePrice = 0;// 定义基础票价变量，初始化为0

    if (ticketName == "标准票")// 如果票种为“标准票”，包含常规日、特殊常规日/高峰日、特别高峰日
    {
        if (dayType == "常规日")// 判断日期类型：常规日
        {
            basePrice = 475;// “常规日”时票价为475
        }
        else if (dayType == "特殊常规日/高峰日")// 判断日期：特殊常规日/高峰日
        {
            basePrice = 599;// “特殊常规日/高峰日” 时票价为599
        }
        else if (dayType == "特别高峰日")// 判断日期：特别高峰日
        {
            basePrice = 799;// “特别高峰日” 时票价为799
        }
    }
    else if (ticketName == "儿童票" || ticketName == "老年票" || ticketName == "残障票")// 票种为“儿童票”或“老年票”或“残障票”时
    {
        if (dayType == "常规日")// 常规日优惠票
        {
            basePrice = 475 * 0.75;// “常规日”时优惠票票价为475*0.75
        }
        else if (dayType == "特殊常规日/高峰日")// 特殊常规日/高峰日优惠票
        {
            basePrice = 599 * 0.75;// “特殊常规日/高峰日” 时票特殊票价为599*0.75
        }
        else if (dayType == "特别高峰日")// 特别高峰日优惠票
        {
            basePrice = 799 * 0.75;// “特别高峰日” 时特殊票票价为799*0.75
        }
    }
    else if (ticketName == "婴幼儿票")// 判断是否婴为幼儿票
    {
        basePrice = 0;
    }

    if (ticketDays == TWO_DAY)// 判断是否选择二日票
    {
        basePrice = basePrice * 2;// 如果是二日票，简化处理，单价乘以2
    }

    return basePrice;// 返回计算得到的单张门票价格
}


// ---------- 查询票价 ----------
/**
 * 函数名：queryTicketPrice
 * 功能：查询票价模块
 * 参数：无
 * 返回值：无
 * 作者：沈家宜
 * 日期：2026-10-14
 */


/**
 * 流程：输入查询日期、票种编号 → 校验日期 → 转换票种名称 → 获取日期类型 → 获取价格 → 输出结果
 */
void queryTicketPrice()
{
    // 文档统一变量名
    int year;
    int month;
    int day;
    int ticketType;
    string ticketName;
    string dayType;
    double price;
    int dateOk;

    // 1.输入并校验查询日期（年 月 日）
    while (true)
    {
        cout << "请输入查询日期（年 月 日）：";
        while (!(cin >> year >> month >> day) || !(cin.peek() == '\n'))
        {
            cout << "输入格式错误，请重新输入三个整数（年 月 日）。" << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        if (checkDay(year, month, day) == 1)
        {
            break;
        }
    }

    // 3.输入票种编号（1标准 2儿童 3老年 4残障 5婴幼儿）
    cout << "请输入票种编号（1标准 2儿童 3老年 4残障 5婴幼儿）：";
    while (!(cin >> ticketType) || ticketType < TICKET_STANDARD || ticketType > TICKET_BABY || !(cin.peek() == '\n'))
    {
        cout << "票种编号输入错误，请重新输入1到5之间的数字。" << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    // 将票种编号转为票种名称
    switch(ticketType)// 根据票种编号，匹配对应的文字票名
    {
        case TICKET_STANDARD:// 编号1：标准票
            ticketName = "标准票";// 将票名字符串赋值为"标准票"
            break;// 跳出switch分支，不再继续判断
        case TICKET_CHILD:// 编号2：儿童票
            ticketName = "儿童票";
            break;
        case TICKET_ELDER:// 编号3：老年票
            ticketName = "老年票";
            break;
        case TICKET_DISABLED:// 编号4：残障票
            ticketName = "残障票";
            break;
        case TICKET_BABY:// 编号5：婴幼儿票
            ticketName = "婴幼儿票";
            break;
        default:
            return;
    }

    // 调用getDayType()获取日期类型
    dayType = getDayType(year, month, day);

    // 查询票价模块默认是【一日票】，所以传入 ONE_DAY
    price = getPrice(ticketName, dayType, ONE_DAY);

    // 输出：日期类型 + 票种名称 + 价格
    cout << "\n=====票价查询结果=====" << endl;
    cout << "日期类型：" << dayType << endl;
    cout << "票种名称：" << ticketName << endl;
    cout << "一日票价格：" << price << " 元" << endl;
    cout << "======================\n" << endl;
}


// ---------- 购买门票 ----------
/**
 * 函数名：buyTicket
 * 功能：购票
 * 参数：无
 * 返回值：无
 * 作者：徐雅蓉
 * 日期：2026-10-16
 */
void buyTicket()
{
    int birthYear, birthMonth, birthDay;
    int visitYear, visitMonth, visitDay;
    int shifou;
    int ticketDays;
    string ticketDaysName;
    int count;
    int dateOk;
    int age;
    int ticketCount = 0;
    double total = 0;
    struct ticketInfo   // 定义一个结构体，用于存储每张票的信息
    {
        int age;
        string ticketName;
        string dayType;
        string ticketDaysName;
        double price;
    };

    // 票数
    cout << "请输入购票数量（购票数量不超过5张）：";
    while (true)
    {
        while (!(cin >> count) || (count <= 0) || !(cin.peek() == '\n'))
        {
            cout << "输入格式错误，请重新输入一个正整数：";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        if (count <= 5)
        {
            break;
        }
        cout << "每次最多购买5张票，请重新输入购票数量：";
    }
    
    //根据票数创建储存每张票信息的数组
    vector<ticketInfo> ticket(count);

    while (count--)
    {
        cout << "\n=====第" << ++ticketCount << "张票=====" << endl;
        while (true)
        {
            // 出生日期
            while (1)
            {
                cout << "请输入购票人出生日期（年 月 日）：";
                while (!(cin >> birthYear >> birthMonth >> birthDay) || !(cin.peek() == '\n'))
                {
                    cout << "输入格式错误，请重新输入三个整数（年 月 日）：";
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                }
                dateOk = checkDay(birthYear, birthMonth, birthDay);
                if (dateOk == 1)
                {
                    break;
                }
            }
            // 入园日期
            while (1)
            {
                cout << "请输入入园日期（年 月 日）：";
                    while (!(cin >> visitYear >> visitMonth >> visitDay) || !(cin.peek() == '\n'))
                    {
                    cout << "输入格式错误，请重新输入三个整数（年 月 日）：";
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                }
                dateOk = checkDay(visitYear, visitMonth, visitDay);
                if (dateOk == 1)
                {
                 break;
                }   
            }
            // 出生日期不能晚于入园日期
            age = calculateAge(birthYear, birthMonth, birthDay,visitYear, visitMonth, visitDay);
            if (age >= 0)
            {
                break;
            }
            cout << "出生日期晚于入园日期，请重新输入。" << endl;
        }
        ticket[(ticketCount-1)].age = age;

        // 日期类型
        string dayType = getDayType(visitYear, visitMonth, visitDay);
        ticket[(ticketCount-1)].dayType = dayType;

        // 票种
        cout << "是否为残障票（1 是 0 否）：";
        while (!(cin >> shifou) || (shifou != 0 && shifou != 1) || !(cin.peek() == '\n'))
        {
            cout << "输入格式错误，请重新输入1或0：";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        bool hasDisability = (shifou == 1);
        string ticketName = getTicketType(age, hasDisability);
        ticket[(ticketCount-1)].ticketName = ticketName;

        // 天数
        cout << "请输入票的类型（1 一日票 2 二日票）：";
        while (!(cin >> ticketDays) || (ticketDays != 1 && ticketDays != 2) || !(cin.peek() == '\n'))
        {
            cout << "输入格式错误，请重新输入1或2：";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        if (ticketDays == ONE_DAY)
        {
            ticketDaysName = "一日票";
        }
        else
        {
            ticketDaysName = "二日票";
        }
        ticket[(ticketCount-1)].ticketDaysName = ticketDaysName;
        
        // 单价
        double price = getPrice(ticketName, dayType, ticketDays);
        ticket[(ticketCount-1)].price = price;
        
        // 累加总价
        total += price; 
        }
    count = 0;  // 重置count用于输出
    // 输出
    cout << "\n======== 支付窗口 ========" << "\n";
    while (ticketCount--)
    {
        cout << "\n=====第" << ++count << "张票=====" << "\n";
        cout << "年龄：" << ticket[(count-1)].age << "\n";
        cout << "票种：" << ticket[(count-1)].ticketName << "\n";
        cout << "日期类型：" << ticket[(count-1)].dayType << "\n";
        cout << "门票类型：" << ticket[(count-1)].ticketDaysName << "\n";
        cout << "单价：" << ticket[(count-1)].price << " 元\n";
    }
    cout << "\n=====总计=====" << "\n";
    cout << "数量：" << count << "\n";
    cout << "应付金额：" << total << " 元\n";
}


// ---------- 菜单显示 ----------
/**
 * 函数名：showMenu
 * 功能：显示主菜单
 * 参数：无
 * 返回值：无
 * 作者：刘恋
 * 日期：2026-10-16
 */
void showMenu()
{
    cout << "========== 游乐园票务系统 ==========" << endl;
    cout << "1. 查询票价" << endl;
    cout << "2. 购买门票" << endl;
    cout << "3. 退出系统" << endl;
    cout << "请输入您的选择（1-3）：";
}


// ---------- 系统主循环 ----------
/**
 * 函数名：runSystem
 * 功能：运行整个票务系统，控制主菜单循环
 * 参数：无
 * 返回值：无
 * 作者：D
 * 日期：2026-10-16
 */
void runSystem()
{
    int choice;   // 用户主菜单选择
    char again;   // 是否继续

    while (true)
    {
        showMenu();

        while (!(cin >> choice) || (choice < 1 || choice > 3) || !(cin.peek() == '\n'))
        {
            cout << "输入格式错误，请重新输入1到3之间的数字。" << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        switch (choice)
        {
            case 1:
                queryTicketPrice();
                break;
            case 2:
                buyTicket();
                break;
            case 3:
                cout << "感谢使用，再见！" << endl;
                return;
            default:
                cout << "输入有误，请重新选择。" << endl;
                continue;
        }

        cout << "\n是否继续查询或购买？（Y/N）：";
        cin >> again;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        if (again != 'Y' && again != 'y')
        {
            return;
        }

    }
}
