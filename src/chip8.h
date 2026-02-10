#pragma once

#include <cstdint>
#include <functional>

struct pixel {
	uint8_t a, b, g, r;
};

struct Chip8 {
	uint16_t PC = 0x200;
	uint16_t I = 0x0;

	uint16_t DT = 0x0;
	uint16_t ST = 0x0;

	uint16_t SP = 0xEA0;

	uint8_t V[0x10];
	uint8_t memory[0x1000];

	Chip8();

	bool load_program(const char* path);
	void update_pixels(pixel* pixels);

	uint16_t fetch();
	std::function<void(Chip8*, uint16_t)> decode(uint16_t code);

	void run_op(bool start = 0);
	
	void OP_00E0(uint16_t code);
	void OP_00EE(uint16_t code);
	void OP_0NNN(uint16_t code);
	void OP_1NNN(uint16_t code);
	void OP_2NNN(uint16_t code);
	void OP_3XNN(uint16_t code);
	void OP_4XNN(uint16_t code);
	void OP_5XY0(uint16_t code);
	void OP_6XNN(uint16_t code);
	void OP_7XNN(uint16_t code);
	void OP_8XY0(uint16_t code);
	void OP_8XY1(uint16_t code);
	void OP_8XY2(uint16_t code);
	void OP_8XY3(uint16_t code);
	void OP_8XY4(uint16_t code);
	void OP_8XY5(uint16_t code);
	void OP_8XY6(uint16_t code);
	void OP_8XY7(uint16_t code);
	void OP_8XYE(uint16_t code);
	void OP_9XY0(uint16_t code);
	void OP_ANNN(uint16_t code);
	void OP_BNNN(uint16_t code);
	void OP_CXNN(uint16_t code);
	void OP_DXYN(uint16_t code);
	void OP_EX9E(uint16_t code);
	void OP_EXA1(uint16_t code);
	void OP_FX07(uint16_t code);
	void OP_FX0A(uint16_t code);
	void OP_FX15(uint16_t code);
	void OP_FX18(uint16_t code);
	void OP_FX1E(uint16_t code);
	void OP_FX29(uint16_t code);
	void OP_FX33(uint16_t code);
	void OP_FX55(uint16_t code);
	void OP_FX65(uint16_t code);
	void NOP(uint16_t code);
};
