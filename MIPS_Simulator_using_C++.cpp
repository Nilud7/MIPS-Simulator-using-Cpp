/*This is a project for my Computer Architecture class (CS 320) where
I created a simulator that mimics Qt Spim to process MIPS files and
generates outcomes as expected by Qt Spim. You can run this file with the 
case files (provided by professor Dr. Sean McCulloch of Ohio Wesleyan University)
on a terminal and compare the outputs with Qt Spim if you would like. My code uses
an integer based solution but a string based solution is an alternative route to go
as well.*/

#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <cmath>

using namespace std;

vector <string> mem(3000); //memory is 3000 and not 12000 as it is integer based, not character based
int PC = 0; //program counter, increases according to the function or by 1 by default after
//every function
vector <int> registers(32); //registers follow the same order as the one provided in the green shert
bool running = true; //global variable to check if the program should be running

//this function takes a hexadecimal and returns the binary representation of the value
string hex_to_bin (string hexa)
{
    string bin = "";
    for (int i = 0; i < hexa.length(); i++)
    {
        if (hexa[i] == '0')
            bin = bin + "0000";
        else if (hexa[i] == '1')
            bin = bin + "0001";
        else if (hexa[i] == '2')
            bin = bin + "0010";
        else if (hexa[i] == '3')
            bin = bin + "0011";
        else if (hexa[i] == '4')
            bin = bin + "0100";
        else if (hexa[i] == '5')
            bin = bin + "0101";
        else if (hexa[i] == '6')
            bin = bin + "0110";
        else if (hexa[i] == '7')
            bin = bin + "0111";
        else if (hexa[i] == '8')
            bin = bin + "1000";
        else if (hexa[i] == '9')
            bin = bin + "1001";
        else if (hexa[i] == 'a')
            bin = bin + "1010";
        else if (hexa[i] == 'b')
            bin = bin + "1011";
        else if (hexa[i] == 'c')
            bin = bin + "1100";
        else if (hexa[i] == 'd')
            bin = bin + "1101";
        else if (hexa[i] == 'e')
            bin = bin + "1110";
        else if (hexa[i] == 'f')
            bin = bin + "1111";
    }
    return bin;
}

//This function takes a binary number and does the unsigned conversion to decimal
double u_bin_to_dec (string binary_code)
{
    int n = binary_code.length();
    double dec_val = 0;
    for (int i = 0; i < n; i++)
    {
        if (binary_code[i] == '0')
        {
            dec_val = dec_val + 0;
        }
        else
        {
            dec_val = dec_val + pow(2, (n-i-1));
        }
    }
    return dec_val;
}

//This function takes a binary code and converts into decimal considering two's complement
double s_bin_to_dec (string binary_code)
{
    int n = binary_code.length();
    double dec_val = 0;
    if (binary_code[0] == '1')
    {
        dec_val = dec_val - pow(2, (n-1));
    }
    for (int i = 1; i < n; i++)
    {
        if (binary_code[i] == '0')
        {
            dec_val = dec_val + 0;
        }
        else
        {
            dec_val = dec_val + pow(2, (n-i-1));
        }
    }
    return dec_val;
}

//This function takes three register numbers rd, rs, rt
//R[rd] = R[rs] + R[rt]
void Add(int rd, int rs, int rt)
{
    registers[rd] = registers[rs] + registers[rt];
    PC = PC + 1;
}

//This function takes three register numbers rd, rs, rt
//R[rd] = R[rs] & R[rt]
void And(int rd, int rs, int rt)
{
    registers[rd] = registers[rs] & registers[rt];
    PC = PC + 1;
}

//This function takes one register number rs
//PC = R[rs]
void jr(int rs)
{
    PC = registers[rs];
}

//This function takes three register numbers rd, rs, rt
//R[rd] = ~(R[rs] | R[rt])
void Nor(int rd, int rs, int rt)
{
    registers[rd] = ~(registers[rs] | registers[rt]);
    PC = PC + 1;
}

//This function takes three register numbers rd, rs, rt
//R[rd] = (R[rs] | R[rt])
void Or(int rd, int rs, int rt)
{
    registers[rd] = (registers[rs] | registers[rt]);
    PC = PC + 1;
}

//This function takes three register numbers rd, rs, rt
//R[rd] = if (R[rs] < R[rt]) then the value is 1 or 0
void slt(int rd, int rs, int rt)
{
    registers[rd] = ((registers[rs] < registers[rt]) ? 1: 0);
    PC = PC + 1;
}

//This function takes three register numbers rd, rs, rt
//R[rd] = R[rt] shifted left by shamt amount
void sll(int rd, int rt, int shamt)
{
    int x = registers[rt];
    x << shamt;
    registers[rd] = x;
    PC = PC + 1;
}

//This function takes three register numbers rd, rs, rt
//R[rd] = R[rt] shifted right by shamt amount
void srl(int rd, int rt, int shamt)
{
    int x = registers[rt];
    x >> shamt;
    registers[rd] = x;
    PC = PC + 1;
}

//This function takes three register numbers rd, rs, rt
//R[rd] = R[rs] - R[rt]
void Sub(int rd, int rs, int rt)
{
    registers[rd] = registers[rs] - registers[rt];
    PC = PC + 1;
}

//This function takes no parameters
//It does various functions depending on the value of $v0 (R[2])
void Syscall()
{
    if (registers[2] == 5)
    {//reading an int into $v0
        int x;
        cin >> x;
        registers[2] = x;
    }
    else if (registers[2] == 1)
    {//printing the int in $a0
        cout << registers[4] << endl;
    }
    else if (registers[2] == 0)
    {//dumping the values of all 32 registers
        for (int i = 0; i < 32; i++)
        {
            cout << "Register " << i << ": " << registers[i] << endl;
        }
    }
    else if (registers[2] == 10)
    {//ending the program and dumping the values of all 32 registers
        for (int i = 0; i < 32; i++)
        {
            cout << "Register " << i << ": " << registers[i] << endl;
        }
        running = false;
    }
    else
    {//this value is unrecognized and the program is halted
        cout << "Error!" << endl;
        running = false;
    }
}

//This function takes a 32-bit binary number
//breaks down the registers, opcode, shamt and funct and calls
//functions accordingly
void R_type_instruction(string binary_code)
{
    string opcode = binary_code.substr(0, 6); //got the opcode
    string rs_s = binary_code.substr(6, 5);
    int rs = u_bin_to_dec(rs_s); //got rs
    string rt_s = binary_code.substr(11, 5);
    int rt = u_bin_to_dec(rt_s); //got rt
    string rd_s = binary_code.substr(16, 5);
    int rd = u_bin_to_dec(rd_s); //got rd
    string shamt_s = binary_code.substr(21, 5);
    int shamt = s_bin_to_dec(shamt_s); //got shamt
    string funct = binary_code.substr(26, 6); //got the funct
    //checking the funct and calling the functions accordingly
    if (funct == "100000") //20 in hex
        Add(rd, rs, rt);
    else if (funct == "100100") //24 in hex
        And(rd, rs, rt);
    else if (funct == "001000") //8 in hex
        jr(rs);
    else if (funct == "100111") //27 in hex
        Nor(rd, rs, rt);
    else if(funct == "100101") //25 in hex
        Or(rd, rs, rt);
    else if (funct == "101010") //2A in hex
        slt(rd, rs, rt);
    else if (funct == "000000") //0 in hex
        sll(rd, rt, shamt);
    else if (funct == "000010") //2 in hex
        srl (rd, rt, shamt);
    else if (funct == "100010") //22 in hex
        Sub(rd, rs, rt);
    else if (funct == "001100") //C in hex
        Syscall();
}

//This function takes two register numbers and an immediate value
//if rt = 29, it is stack pointer and thus immediate is equal the value of immediate divided by 4
//then or even otherwise:
//R[rt] = R[rs] + immediate
void Addi(int rt, int rs, int immediate)
{
    if (rt == 29)
    {
        immediate = (immediate/4);
    }
    registers[rt] = registers[rs] + immediate;
    PC = PC + 1;
}

//This function takes two register numbers and an immediate value
//R[rd] = R[rs] & immediate
void Andi(int rt, int rs, int immediate)
{
    registers[rt] = (registers[rs] & immediate);
    PC = PC + 1;
}

//This function takes two register numbers and an immediate value
//if the values R[rs] == R[rt], PC = immediate + 1
void beq(int rs, int rt, int immediate)
{
    if(registers[rs] == registers[rt])
    {
        PC = PC + immediate + 1;
    }
    else
    {
        PC = PC + 1;
    }
}

//This function takes two register numbers and an immediate value
//if the values R[rs] != R[rt], PC = immediate + 1
void bne(int rs, int rt, int immediate)
{
    if(registers[rs] != registers[rt])
    {
        PC = PC + immediate + 1;
    }
    else
    {
        PC = PC + 1;
    }
}

//This function takes one register number and a string immediate
//This function does a sign conversion on immediate and sets the register rt's value equal to this
void lui(int rt, string immediate)
{
    registers[rt] = s_bin_to_dec(immediate);
    PC = PC + 1;
}

//This function takes two register numbers and an immediate value
//This function first takes the memory at position value equal to
//R[rs] + immediate, converts it into a binary, converts this into an unsigned
//integer and stores it in rt's register
void lw(int rt, int rs, int immediate)
{
    registers[rt] = u_bin_to_dec(hex_to_bin(mem[registers[rs] + immediate]));
    PC = PC + 1;
}

//This function takes two register numbers and an immediate value
//R[rt] = R[rs] | immediate
void ori(int rt, int rs, int immediate)
{
    registers[rt] = registers[rs] | immediate;
    PC = PC + 1;
}

//This function takes two register numbers and an immediate value
//R[rt] = if (R[rs] < immediate) then the value is 1 or 0
void slti(int rt, int rs, int immediate)
{
    registers[rt] = ((registers[rs] < immediate) ? 1: 0);
    PC = PC + 1;
}

//This function takes two register numbers and an immediate value
//THis function computes the address in memory by adding the value in rs' register and immediate
//and stores the vlaue of rt's register directly in the memory directly (no conversion)
void sw(int rs, int immediate, int rt)
{
    mem[registers[rs] + immediate] = registers[rt];
    PC = PC + 1;
}

//This function takes a 32-bit binary number
//breaks down the registers, opcode, and immediate and calls
//functions accordingly
void I_type_instruction(string binary_code)
{
    string opcode = binary_code.substr(0, 6); //got the opcode
    string rs_s = binary_code.substr(6, 5);
    int rs = u_bin_to_dec(rs_s); //got the rs
    string rt_s = binary_code.substr(11, 5);
    int rt = u_bin_to_dec(rt_s); //got the rt
    string immediate_s = binary_code.substr(16, 16);
    int immediate; //the integer value of immediate
    //immediate goes through signed conversion for arithmetic operations
    //and goes through unsigned conversion otherwise
    if (opcode == "001000") //8 in hex
    {
        immediate = s_bin_to_dec(immediate_s);
        Addi(rt, rs, immediate);
    }
    else if (opcode == "001100") //C in hex
    {
        immediate = u_bin_to_dec(immediate_s);
        Andi(rt, rs, immediate);
    }
    else if (opcode == "000100") //4 in hex
    {
        immediate = u_bin_to_dec(immediate_s);
        beq(rs, rt, immediate);
    }
    else if (opcode == "000101") //5 in hex
    {
        immediate = u_bin_to_dec(immediate_s);
        bne(rs, rt, immediate);
    }
    else if (opcode == "001111") //F in hex
    {
        lui(rt, (immediate_s + "0000000000000000"));
    }
    else if (opcode == "100011") //23 in hex
    {
        immediate = s_bin_to_dec(immediate_s);
        lw(rt, rs, immediate);
    }
    else if (opcode == "001101") //D in hex
    {
        immediate = u_bin_to_dec(immediate_s);
        ori(rt, rs, immediate);
    }
    else if (opcode == "001010") //A in hex
    {
        immediate = s_bin_to_dec(immediate_s);
        slti(rt, rs, immediate);
    }
    else if (opcode == "101011") //2B in hex
    {
        immediate = s_bin_to_dec(immediate_s);
        sw(rs, immediate,rt);
    }
}

//This function takes an address in the integer form as a parameter
//This function sets PC to the address passed as the parameter
void J(int address)
{
    PC = address;
}

//This function takes an integer and an address as its parameters
//This function sets the nth value of the registers vector to (PC + 2)
//and sets the PC = address
void Jal(int n, int address)
{
    registers[n] = PC + 2;
    PC = address;
}

//This function takes a 32-bit binary number
//breaks down the opcode and address and calls
//functions accordingly
void J_type_instruction(string binary_code)
{
    string opcode = binary_code.substr(0, 6); //got opcode
    string address_s = binary_code.substr(6, 26); //got address
    int address = u_bin_to_dec(address_s); //storing the address as an int
    if (opcode == "000010") //2 in hex
        J(address);
    else if (opcode == "000011") //3 in hex
        Jal(31, address);
}

void MIPS_Simulator (string machine_code)
{
    string bin_code = hex_to_bin(machine_code);
    string opcode = bin_code.substr(0, 6);
    if (opcode == "000000")
    {
        R_type_instruction(bin_code);
    }
    else
    {
        if ((opcode == "000010") || (opcode == "000011"))
        {
            J_type_instruction(bin_code);
        }
        else
        {
            I_type_instruction(bin_code);
        }
    }
}

int main()
{
    string filename;
    ifstream fin;
    cout << "Enter filename: ";
    cin >> filename;
    fin.open(filename.data());
    while (!fin.is_open())
    {
        cout << "Enter valid filename: ";
        cin >> filename;
        fin.open(filename.data());
    }
    //we have read the file
    registers[28] = 1000; //$8p
    registers[29] = 3000; //$sp
    int i = 0; //to count the number of machine instructions in each file
    while (!fin.eof())
    {
        string machine_code;
        fin >> machine_code;
        mem[i] = machine_code;
        i++; //counting the number of machine codes
    }
    int j = 0; //initial value max value is equal to the number of machine instructions
    while ((j <= i) && (running))
    {
        MIPS_Simulator(mem[j]); //calling the simulator
        j++; //count this instruction out
    }
    return 0;
}