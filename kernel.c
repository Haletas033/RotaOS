static int cursor_pos = 0;

static void outb(unsigned short port, unsigned char value) {
	__asm__ volatile ("outb %0, %1" : : "a"(value), "Nd"(port));
}

void move_cursor(const unsigned short pos) {
	outb(0x3D4, 0x0F);
	outb(0x3D5, pos & 0xFF);

	outb(0x3D4, 0x0E);
	outb(0x3D5, (pos >> 8) & 0xFF);
}

void clear_screen(volatile unsigned short *video, const unsigned short chr) {
	for (int i = 0; i < 80*25; i++) {
		video[i] = chr;
	}
	cursor_pos = 0;
	move_cursor(0);
}

void print_char(volatile unsigned short *video, const unsigned char chr, const unsigned char attrs) {
	if (chr == '\n') {
		cursor_pos += 80 - (cursor_pos % 80);
	} else {
		video[cursor_pos++] = (attrs << 8) | chr;
	}
	move_cursor(cursor_pos);
}

void print_str(volatile unsigned short *video, const char *msg, const unsigned char attrs) {
	int str_i = 0;
	while (msg[str_i] != '\0') {
		print_char(video, msg[str_i++], attrs);
	}
}

void start_kernel(void) {
	volatile unsigned short *video = (unsigned short *) 0xB8000;
	clear_screen(video, 0x0F20);

	for (int i = 0; i < 16; i++) {
		print_char(video, 0xDB, i & 0x0F);
	}
	print_char(video, '\n', 0x00);

	print_str(video, "Welcome to Rota OS v0.0.1\n\n", 0x0F);

	print_str(video, "character set: \n", 0x0F);

	for (int i = 0x01; i <= 0xFF; i++) {
		if (i % 16 == 0) { print_char(video, '\n', 0x00); }
		print_char(video, i, 0x0F);
	}

	while (1) {
		__asm("HLT");
	}
}
