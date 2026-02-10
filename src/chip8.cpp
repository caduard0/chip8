#include "chip8.h"

#include <cstdint>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <iostream>

Chip8::Chip8()
{
	memset(this->V, 0, 0x10);
	memset(this->memory, 0, 0x1000);
}

bool Chip8::load_program(const char* path) 
{
	char buffer[0x1000 - 0x200];
	std::ifstream is(path, std::ifstream::binary | std::ifstream::ate);
	if (!is.is_open()) return false;

	uint32_t file_size = is.tellg();
	if (file_size > 0x1000 - 0x200) { 
		return false;
	}
	is.seekg(0, is.beg);
	
	is.read(buffer, file_size);

	memcpy(this->memory + 0x200, buffer, file_size);

	is.close();
	return true;
}

void Chip8::update_pixels(pixel* pixels)
{
	pixel color = {0xFF, 0x0, 0x90, 0xD0};
	for (int i = 0, j = 0; i < 0x100; i++, j+=8) {
		uint8_t value = memory[0xF00 + i];


		pixels[j+7] = ((value & 0x1) == 1) ? color : pixels[j+7]; value >>= 1;
		pixels[j+6] = ((value & 0x1) == 1) ? color : pixels[j+6]; value >>= 1;
		pixels[j+5] = ((value & 0x1) == 1) ? color : pixels[j+5]; value >>= 1;
		pixels[j+4] = ((value & 0x1) == 1) ? color : pixels[j+4]; value >>= 1;
		pixels[j+3] = ((value & 0x1) == 1) ? color : pixels[j+3]; value >>= 1;
		pixels[j+2] = ((value & 0x1) == 1) ? color : pixels[j+2]; value >>= 1;
		pixels[j+1] = ((value & 0x1) == 1) ? color : pixels[j+1]; value >>= 1;
		pixels[j+0] = ((value & 0x1) == 1) ? color : pixels[j+0];
	}

}

uint16_t Chip8::fetch()
{
	return (memory[PC] << 8) | (memory[PC+1]);
}

std::function<void(Chip8*, uint16_t)> Chip8::decode(uint16_t code)
{
	uint8_t first_half = code >> 12;
	uint8_t last_half = code & 0xF;
	uint8_t last_byte = code & 0xFF;

	switch (first_half) {
		case 0x0:
			switch (code) {
				case 0x00E0:
					return &Chip8::OP_00E0;
				case 0x00EE:
					return &Chip8::OP_00EE;
				default:
					return &Chip8::OP_0NNN;
			}
		case 0x1:
			return &Chip8::OP_1NNN;
		case 0x2:
			return &Chip8::OP_2NNN;
		case 0x3:
			return &Chip8::OP_3XNN;
		case 0x4:
			return &Chip8::OP_4XNN;
		case 0x5:
			return &Chip8::OP_5XY0;
		case 0x6:
			return &Chip8::OP_6XNN;
		case 0x7:
			return &Chip8::OP_7XNN;
		case 0x8:
			switch (last_half) {
				case 0x0:
					return &Chip8::OP_8XY0;
				case 0x1:
					return &Chip8::OP_8XY1;
				case 0x2:
					return &Chip8::OP_8XY2;
				case 0x3:
					return &Chip8::OP_8XY3;
				case 0x4:
					return &Chip8::OP_8XY4;
				case 0x5:
					return &Chip8::OP_8XY5;
				case 0x6:
					return &Chip8::OP_8XY6;
				case 0x7:
					return &Chip8::OP_8XY7;
				case 0xE:
					return &Chip8::OP_8XYE;
			}
		case 0x9:
			return &Chip8::OP_9XY0;
		case 0xA:
			return &Chip8::OP_ANNN;
		case 0xB:
			return &Chip8::OP_BNNN;
		case 0xC:
			return &Chip8::OP_CXNN;
		case 0xD:
			return &Chip8::OP_DXYN;
		case 0xE:
			switch (last_byte) {
				case 0x9E:
					return &Chip8::OP_EX9E;
				case 0xA1:
					return &Chip8::OP_EXA1;
			}
		case 0xF:
			switch (last_byte) {
				case 0x07:
					return &Chip8::OP_FX07;
				case 0x0A:
					return &Chip8::OP_FX0A;
				case 0x15:
					return &Chip8::OP_FX15;
				case 0x18:
					return &Chip8::OP_FX18;
				case 0x1E:
					return &Chip8::OP_FX1E;
				case 0x29:
					return &Chip8::OP_FX29;
				case 0x33:
					return &Chip8::OP_FX33;
				case 0x55:
					return &Chip8::OP_FX55;
				case 0x65:
					return &Chip8::OP_FX65;
			}
	}
	return &Chip8::NOP;
}


void Chip8::run_op(bool start)
{
	static int counter = 0;
	//if (counter >= 242) { return; }
	uint16_t code = fetch();
	std::function<void(Chip8*, uint16_t)> op = decode(code);
	op(this, code);
}
