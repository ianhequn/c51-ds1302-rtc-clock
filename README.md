# C51 DS1302 RTC Clock

一个基于 51 单片机的 DS1302 实时时钟学习项目，重点练习三线串行通信、BCD/十进制转换、寄存器读写和时间读取流程。

## What I Learned

- DS1302 的通信不是 I2C，而是 CE / SCLK / IO 三线时序。
- DS1302 时间寄存器使用 BCD 编码，读写前后需要转换。
- 写时间前要先关闭写保护，写完再打开写保护。
- 底层通信和上层寄存器操作应该分层：先写 `WriteByte/ReadByte`，再封装 `WriteReg/ReadReg`。

## Project Structure

- `src/main.c`: complete DS1302 read/write demo
- `.gitignore`: Keil/C51 build artifact ignores

## Notes

This repository is a learning-oriented C51 peripheral demo. It focuses on making the RTC communication logic clear rather than building a full clock UI.
