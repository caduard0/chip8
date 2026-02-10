#include "chip8.h"
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>

static inline uint16_t get_0111(uint16_t code) { return code & 0x0FFF; }
static inline uint16_t get_0011(uint16_t code) { return code & 0x00FF; }
static inline uint16_t get_0001(uint16_t code) { return code & 0x000F; }
static inline uint16_t get_0100(uint16_t code) { return (code >> 8) & 0x000F; }
static inline uint16_t get_0010(uint16_t code) { return (code >> 4) & 0x000F; }

void Chip8::OP_00E0(uint16_t code)
{
}

void Chip8::OP_00EE(uint16_t code)
{
	SP -= 2;
	PC = (memory[SP] << 8) + memory[SP+1];
}

void Chip8::OP_0NNN(uint16_t code)
{
}

void Chip8::OP_1NNN(uint16_t code)
{
	uint16_t NNN = get_0111(code);

	PC = NNN;
}

void Chip8::OP_2NNN(uint16_t code)
{
	uint16_t NNN = get_0111(code);

	PC += 2;

	memory[SP] = get_0100(PC);
	memory[SP+1] = get_0011(PC);

	SP += 2;

	PC = NNN;
}

void Chip8::OP_3XNN(uint16_t code)
{
	uint16_t X = get_0100(code);
	uint16_t NN = get_0011(code);

	if (V[X] == NN) {
		PC += 2;
	}
	PC += 2;
}

void Chip8::OP_4XNN(uint16_t code)
{
	uint16_t X = get_0100(code);
	uint16_t NN = get_0011(code);

	if (V[X] != NN) {
		PC += 2;
	}
	PC += 2;
}

void Chip8::OP_5XY0(uint16_t code)
{
	uint16_t X = get_0100(code);
	uint16_t Y = get_0010(code);

	if (V[X] == V[Y]) {
		PC += 2;
	}
	PC += 2;
}

void Chip8::OP_6XNN(uint16_t code)
{
	uint16_t X = get_0100(code);
	uint16_t NN = get_0011(code);

	V[X] = NN;
	PC += 2;
}

void Chip8::OP_7XNN(uint16_t code)
{
	uint16_t X = get_0100(code);
	uint16_t NN = get_0011(code);

	V[X] += NN;
	PC += 2;
}

void Chip8::OP_8XY0(uint16_t code)
{
	uint16_t X = get_0100(code);
	uint16_t Y = get_0010(code);

	V[X] = V[Y];
	PC += 2;
}

void Chip8::OP_8XY1(uint16_t code)
{
	uint16_t X = get_0100(code);
	uint16_t Y = get_0010(code);

	V[X] |= V[Y];
	PC += 2;
}

void Chip8::OP_8XY2(uint16_t code)
{
	uint16_t X = get_0100(code);
	uint16_t Y = get_0010(code);

	V[X] &= V[Y];
	PC += 2;
}

void Chip8::OP_8XY3(uint16_t code)
{
	uint16_t X = get_0100(code);
	uint16_t Y = get_0010(code);

	V[X] ^= V[Y];
	PC += 2;
}

void Chip8::OP_8XY4(uint16_t code)
{
	uint16_t X = get_0100(code);
	uint16_t Y = get_0010(code);

	V[X] += V[Y];

	if (V[X] < V[Y]) V[0xF] = 1;
	else 			 V[0xF] = 0;

	PC += 2;
}

void Chip8::OP_8XY5(uint16_t code)
{
	uint16_t X = get_0100(code);
	uint16_t Y = get_0010(code);

	V[X] -= V[Y];

	if (V[X] > V[Y]) V[0xF] = 1;
	else 			 V[0xF] = 0;

	PC += 2;
}

void Chip8::OP_8XY6(uint16_t code)
{
	uint16_t X = get_0100(code);
	uint16_t Y = get_0010(code);

	V[X] = V[Y];

	V[X] >>= 1;

	V[0xF] = V[Y] & 0x1;

	PC += 2;
}

// ??
void Chip8::OP_8XY7(uint16_t code)
{
	uint16_t X = get_0100(code);
	uint16_t Y = get_0010(code);

	V[X] = V[Y] - V[X];

	if (V[X] > V[Y]) V[0xF] = 1;
	else 			 V[0xF] = 0;

	PC += 2;
}

void Chip8::OP_8XYE(uint16_t code)
{
	uint16_t X = get_0100(code);
	uint16_t Y = get_0010(code);

	V[X] = V[Y];

	V[X] <<= 1;

	V[0xF] = (V[Y] >> 15) & 0x1;

	PC += 2;
}

void Chip8::OP_9XY0(uint16_t code)
{
	uint16_t X = get_0100(code);
	uint16_t Y = get_0010(code);

	if (V[X] != V[Y]) {
		PC += 2;
	}
	PC += 2;
}

void Chip8::OP_ANNN(uint16_t code)
{
	uint16_t NNN = get_0111(code);

	I = NNN;

	PC += 2;
}

void Chip8::OP_BNNN(uint16_t code)
{
	uint16_t NNN = get_0111(code);

	PC = NNN + V[0x0];
}

void Chip8::OP_CXNN(uint16_t code)
{
	uint16_t X = get_0100(code);
	uint16_t NN = get_0011(code);

	V[X] = static_cast<uint8_t>(rand()) & 0xFF;

	//printf("%d\n", V[X]);

	PC += 2;
}

void Chip8::OP_DXYN(uint16_t code)
{
	uint16_t X = get_0100(code);
	uint16_t Y = get_0010(code);
	uint16_t N = get_0001(code);

	bool colided = 0;
	for (int y = 0; y < N; y++) {
		int ycoord = (V[Y] + y)%32;
		int xcoord = V[X]%64;
		int address = 0xF00 + ycoord*8 + xcoord/8;

		memory[address] ^= memory[I + y] >> (xcoord%8);
		if (xcoord <= 64-8) {
			memory[address+1] ^= memory[I + y] << (8 - xcoord%8);
		} else {
			memory[address-7] ^= memory[I + y] << (8 - xcoord%8);
		}
	}
	V[0xF] = colided;

	PC += 2;
}

void Chip8::OP_EX9E(uint16_t code)
{
	uint16_t X = get_0100(code);

	PC += 2;
}

void Chip8::OP_EXA1(uint16_t code)
{
	uint16_t X = get_0100(code);
}

void Chip8::OP_FX07(uint16_t code)
{
	uint16_t X = get_0100(code);

	V[X] = DT;

	PC += 2;
}

void Chip8::OP_FX0A(uint16_t code)
{
	uint16_t X = get_0100(code);
}

void Chip8::OP_FX15(uint16_t code)
{
	uint16_t X = get_0100(code);

	DT = V[X];

	PC += 2;
}

void Chip8::OP_FX18(uint16_t code)
{
	uint16_t X = get_0100(code);

	ST = V[X];

	PC += 2;
}

void Chip8::OP_FX1E(uint16_t code)
{
	uint16_t X = get_0100(code);

	I += V[X];
	
	PC += 2;
}

void Chip8::OP_FX29(uint16_t code)
{
	uint16_t X = get_0100(code);
	PC += 2;
}

void Chip8::OP_FX33(uint16_t code)
{
	uint16_t X = get_0100(code);

	PC += 2;
}

void Chip8::OP_FX55(uint16_t code)
{
	uint16_t X = get_0100(code);

	memcpy(memory + I, V, 2*X);

	I += X+1;

	PC += 2;
}

void Chip8::OP_FX65(uint16_t code)
{
	uint16_t X = get_0100(code);

	memcpy(V, memory + I, 2*X);

	I += X+1;

	PC += 2;
}

void Chip8::NOP(uint16_t code)
{ 
	PC += 2;
}

