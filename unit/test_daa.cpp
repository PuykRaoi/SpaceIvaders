#include <gtest/gtest.h>

#include "i8080.h"

TEST(Daa, CorrectsBothDigitsAfterBinaryAddition)
{
    CPU_8080 cpu;
    cpu.Initialize();
    cpu.Set_a(0x88);
    cpu.WriteMemoryAt(0x0000, 0x87); // ADD A
    cpu.WriteMemoryAt(0x0001, 0x27); // DAA

    cpu.RegularInstruction();
    ASSERT_EQ(0x10, cpu.Get_a());
    ASSERT_TRUE(cpu.Get_ac());
    ASSERT_TRUE(cpu.Get_cy());

    cpu.RegularInstruction();

    EXPECT_EQ(0x76, cpu.Get_a());
    EXPECT_TRUE(cpu.Get_cy());
    EXPECT_EQ(0x0002, cpu.Get_pc());
}

TEST(Daa, CorrectsLowDigitAndSetsAuxiliaryCarry)
{
    CPU_8080 cpu;
    cpu.Initialize();
    cpu.Set_a(0x0a);
    cpu.WriteMemoryAt(0x0000, 0x27);

    cpu.RegularInstruction();

    EXPECT_EQ(0x10, cpu.Get_a());
    EXPECT_TRUE(cpu.Get_ac());
    EXPECT_FALSE(cpu.Get_cy());
    EXPECT_EQ(0x0001, cpu.Get_pc());
}

TEST(Daa, UsesIncomingAuxiliaryCarry)
{
    CPU_8080 cpu;
    cpu.Initialize();
    cpu.Set_a(0x04);
    cpu.Set_ac(true);
    cpu.WriteMemoryAt(0x0000, 0x27);

    cpu.RegularInstruction();

    EXPECT_EQ(0x0a, cpu.Get_a());
    EXPECT_FALSE(cpu.Get_ac());
    EXPECT_FALSE(cpu.Get_cy());
}

TEST(Daa, PreservesIncomingCarry)
{
    CPU_8080 cpu;
    cpu.Initialize();
    cpu.Set_cy(true);
    cpu.WriteMemoryAt(0x0000, 0x27);

    cpu.RegularInstruction();

    EXPECT_EQ(0x60, cpu.Get_a());
    EXPECT_TRUE(cpu.Get_cy());
}

TEST(Daa, LeavesValidPackedBcdUnchanged)
{
    CPU_8080 cpu;
    cpu.Initialize();
    cpu.Set_a(0x55);
    cpu.WriteMemoryAt(0x0000, 0x27);

    cpu.RegularInstruction();

    EXPECT_EQ(0x55, cpu.Get_a());
    EXPECT_FALSE(cpu.Get_ac());
    EXPECT_FALSE(cpu.Get_cy());
    EXPECT_FALSE(cpu.Get_z());
    EXPECT_FALSE(cpu.Get_s());
    EXPECT_TRUE(cpu.Get_p());
}
