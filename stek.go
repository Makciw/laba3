package main

import (
	"bufio"
	"encoding/binary"
	"fmt"
	"os"
)

const (
	MAX_STACKS = 10
)

/* ===== Один стек ===== */

type Stack struct {
	name string
	data [MAX_SIZE]int
	top  int
}

/* ===== Менеджер стеков ===== */

type StackM struct {
	stacks     [MAX_STACKS]Stack
	stackCount int
}

/* ===== Конструктор ===== */

func NewStackM() *StackM {
	sm := &StackM{}
	sm.stackCount = 0
	for i := 0; i < MAX_STACKS; i++ {
		sm.stacks[i].top = -1
	}
	return sm
}

/* ===== Вспомогательные методы ===== */

func (sm *StackM) findStack(name string) int {
	for i := 0; i < sm.stackCount; i++ {
		if sm.stacks[i].name == name {
			return i
		}
	}
	return -1
}

/* ===== Работа со стеками ===== */

func (sm *StackM) createStack(name string) {
	if sm.findStack(name) != -1 {
		fmt.Println("Стек уже существует.")
		return
	}
	if sm.stackCount >= MAX_STACKS {
		fmt.Println("Достигнут максимум стеков.")
		return
	}

	sm.stacks[sm.stackCount].name = name
	sm.stacks[sm.stackCount].top = -1
	sm.stackCount++
}

func (sm *StackM) pushStack(name string, value int) {
	idx := sm.findStack(name)
	if idx == -1 {
		fmt.Println("Стек не найден.")
		return
	}
	if sm.stacks[idx].top >= MAX_SIZE-1 {
		fmt.Println("Стек переполнен")
		return
	}
	sm.stacks[idx].top++
	sm.stacks[idx].data[sm.stacks[idx].top] = value
}

func (sm *StackM) popStack(name string) (int, bool) {
	idx := sm.findStack(name)
	if idx == -1 {
		fmt.Println("Стек не найден.")
		return 0, false
	}
	if sm.stacks[idx].top < 0 {
		fmt.Println("Стек пуст.")
		return 0, false
	}
	val := sm.stacks[idx].data[sm.stacks[idx].top]
	sm.stacks[idx].top--
	return val, true
}

func (sm *StackM) freeAllStacks() {
	sm.stackCount = 0
}

/* ===== ТЕКСТОВАЯ сериализация ===== */

func (sm *StackM) saveText(filename string) {
	file, err := os.Create(filename)
	if err != nil {
		fmt.Println("Файл не открылся.")
		return
	}
	defer file.Close()

	w := bufio.NewWriter(file)
	fmt.Fprintln(w, sm.stackCount)

	for i := 0; i < sm.stackCount; i++ {
		fmt.Fprintf(w, "%s %d ", sm.stacks[i].name, sm.stacks[i].top+1)
		for j := 0; j <= sm.stacks[i].top; j++ {
			fmt.Fprint(w, sm.stacks[i].data[j], " ")
		}
		fmt.Fprintln(w)
	}
	w.Flush()
}

func (sm *StackM) loadText(filename string) {
	file, err := os.Open(filename)
	if err != nil {
		fmt.Println("Файл не открылся.")
		return
	}
	defer file.Close()

	sm.freeAllStacks()

	r := bufio.NewReader(file)
	fmt.Fscan(r, &sm.stackCount)

	for i := 0; i < sm.stackCount; i++ {
		var name string
		var size int
		fmt.Fscan(r, &name, &size)

		sm.stacks[i].name = name
		sm.stacks[i].top = -1

		for j := 0; j < size; j++ {
			var val int
			fmt.Fscan(r, &val)
			sm.stacks[i].top++
			sm.stacks[i].data[sm.stacks[i].top] = val
		}
	}
}

/* ===== БИНАРНАЯ сериализация ===== */

func (sm *StackM) saveBinary(filename string) {
	file, err := os.Create(filename)
	if err != nil {
		fmt.Println("Файл не открылся.")
		return
	}
	defer file.Close()

	binary.Write(file, binary.LittleEndian, int32(sm.stackCount))

	for i := 0; i < sm.stackCount; i++ {
		nameLen := int32(len(sm.stacks[i].name))
		binary.Write(file, binary.LittleEndian, nameLen)
		file.Write([]byte(sm.stacks[i].name))

		binary.Write(file, binary.LittleEndian, int32(sm.stacks[i].top))

		for j := 0; j <= sm.stacks[i].top; j++ {
			binary.Write(file, binary.LittleEndian, int32(sm.stacks[i].data[j]))
		}
	}
}

func (sm *StackM) loadBinary(filename string) {
	file, err := os.Open(filename)
	if err != nil {
		fmt.Println("Файл не открылся.")
		return
	}
	defer file.Close()

	sm.freeAllStacks()

	var count int32
	binary.Read(file, binary.LittleEndian, &count)
	sm.stackCount = int(count)

	for i := 0; i < sm.stackCount; i++ {
		var nameLen int32
		binary.Read(file, binary.LittleEndian, &nameLen)

		nameBytes := make([]byte, nameLen)
		file.Read(nameBytes)
		sm.stacks[i].name = string(nameBytes)

		var top int32
		binary.Read(file, binary.LittleEndian, &top)
		sm.stacks[i].top = int(top)

		for j := 0; j <= sm.stacks[i].top; j++ {
			var val int32
			binary.Read(file, binary.LittleEndian, &val)
			sm.stacks[i].data[j] = int(val)
		}
	}
}
