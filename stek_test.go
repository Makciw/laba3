package main

import (
	"testing"
)

func TestStackM_CreatePushPop(t *testing.T) {
	sm := NewStackM()

	sm.createStack("s1")
	if sm.stackCount != 1 {
		t.Fatalf("Expected 1 stack, got %d", sm.stackCount)
	}

	sm.pushStack("s1", 10)
	sm.pushStack("s1", 20)

	val, ok := sm.popStack("s1")
	if !ok || val != 20 {
		t.Fatalf("Expected 20, got %d", val)
	}

	val, ok = sm.popStack("s1")
	if !ok || val != 10 {
		t.Fatalf("Expected 10, got %d", val)
	}

	_, ok = sm.popStack("s1")
	if ok {
		t.Fatalf("Expected empty stack")
	}
}

func TestStackM_StackOverflow(t *testing.T) {
	sm := NewStackM()
	sm.createStack("overflow")

	for i := 0; i < MAX_SIZE; i++ {
		sm.pushStack("overflow", i)
	}

	sm.pushStack("overflow", 999)
	if sm.stacks[0].top != MAX_SIZE-1 {
		t.Fatalf("Stack overflowed")
	}
}

func TestStackM_TextSerialization(t *testing.T) {
	sm := NewStackM()
	sm.createStack("stext")
	sm.pushStack("stext", 1)
	sm.pushStack("stext", 2)

	sm.saveText("test.txt")
	sm2 := NewStackM()
	sm2.loadText("test.txt")

	val, _ := sm2.popStack("stext")
	if val != 2 {
		t.Fatalf("Expected 2, got %d", val)
	}
	val, _ = sm2.popStack("stext")
	if val != 1 {
		t.Fatalf("Expected 1, got %d", val)
	}
}

func TestStackM_BinarySerialization(t *testing.T) {
	sm := NewStackM()
	sm.createStack("sbinary")
	sm.pushStack("sbinary", 5)
	sm.pushStack("sbinary", 10)

	sm.saveBinary("bin_test.dat")
	sm2 := NewStackM()
	sm2.loadBinary("bin_test.dat")

	val, _ := sm2.popStack("sbinary")
	if val != 10 {
		t.Fatalf("Expected 10, got %d", val)
	}
	val, _ = sm2.popStack("sbinary")
	if val != 5 {
		t.Fatalf("Expected 5, got %d", val)
	}
}

func TestStackM_FindStack(t *testing.T) {
	sm := NewStackM()
	idx := sm.findStack("nonexistent")
	if idx != -1 {
		t.Fatalf("Expected -1 for non-existent stack")
	}
	sm.createStack("s1")
	idx = sm.findStack("s1")
	if idx != 0 {
		t.Fatalf("Expected index 0, got %d", idx)
	}
}

func TestStackM_FreeAllStacks(t *testing.T) {
	sm := NewStackM()
	sm.createStack("s1")
	sm.createStack("s2")
	if sm.stackCount != 2 {
		t.Fatalf("Expected 2 stacks")
	}
	sm.freeAllStacks()
	if sm.stackCount != 0 {
		t.Fatalf("Expected 0 stacks after FreeAllStacks")
	}
}
