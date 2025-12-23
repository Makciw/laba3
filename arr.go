package main

import (
	"bufio"
	"encoding/binary"
	"fmt"
	"io"
	"os"
	"strings"
)

const maxArrays = 100

type namedArray struct {
	name     string
	data     []string
	size     int
	capacity int
}

func newNamedArray(name string, capacity int) namedArray {
	return namedArray{
		name:     name,
		data:     make([]string, capacity),
		size:     0,
		capacity: capacity,
	}
}

func (a *namedArray) grow() {
	newCap := a.capacity * 2
	newData := make([]string, newCap)
	copy(newData, a.data)
	a.data = newData
	a.capacity = newCap
}

type ArrayM struct {
	arrays     [maxArrays]namedArray
	arrayCount int
}

func NewArrayM() *ArrayM {
	return &ArrayM{}
}

func (m *ArrayM) findArray(name string) int {
	for i := 0; i < m.arrayCount; i++ {
		if m.arrays[i].name == name {
			return i
		}
	}
	return -1
}

func (m *ArrayM) CreateArray(name string, capacity int) {
	if m.findArray(name) != -1 {
		fmt.Println("Массив уже существует")
		return
	}
	if m.arrayCount >= maxArrays {
		fmt.Println("Превышен лимит массивов")
		return
	}

	m.arrays[m.arrayCount] = newNamedArray(name, capacity)
	m.arrayCount++
}

func (m *ArrayM) PushBack(name, value string) {
	idx := m.findArray(name)
	if idx == -1 {
		fmt.Println("Массив не найден")
		return
	}

	a := &m.arrays[idx]
	if a.size >= a.capacity {
		a.grow()
	}

	a.data[a.size] = value
	a.size++
}

func (m *ArrayM) Insert(name string, index int, value string) {
	idx := m.findArray(name)
	if idx == -1 {
		fmt.Println("Массив не найден")
		return
	}

	a := &m.arrays[idx]
	if index < 0 || index > a.size {
		fmt.Println("Некорректный индекс")
		return
	}

	if a.size >= a.capacity {
		a.grow()
	}

	copy(a.data[index+1:], a.data[index:a.size])
	a.data[index] = value
	a.size++
}

func (m *ArrayM) Get(name string, index int) string {
	idx := m.findArray(name)
	if idx == -1 {
		return ""
	}

	a := &m.arrays[idx]
	if index < 0 || index >= a.size {
		return ""
	}
	return a.data[index]
}

func (m *ArrayM) Set(name string, index int, value string) {
	idx := m.findArray(name)
	if idx == -1 {
		return
	}

	a := &m.arrays[idx]
	if index < 0 || index >= a.size {
		return
	}
	a.data[index] = value
}

func (m *ArrayM) Remove(name string, index int) {
	idx := m.findArray(name)
	if idx == -1 {
		return
	}

	a := &m.arrays[idx]
	if index < 0 || index >= a.size {
		return
	}

	copy(a.data[index:], a.data[index+1:a.size])
	a.size--
}

func (m *ArrayM) Length(name string) int {
	idx := m.findArray(name)
	if idx == -1 {
		return -1
	}
	return m.arrays[idx].size
}

func (m *ArrayM) FreeAll() {
	m.arrayCount = 0
}

/* ================== Serialization ================== */

func (m *ArrayM) SaveText(filename string) {
	file, _ := os.Create(filename)
	defer file.Close()

	w := bufio.NewWriter(file)

	for i := 0; i < m.arrayCount; i++ {
		a := m.arrays[i]
		fmt.Fprintf(w, "%s : ", a.name)
		for j := 0; j < a.size; j++ {
			fmt.Fprint(w, a.data[j])
			if j+1 < a.size {
				fmt.Fprint(w, " ")
			}
		}
		fmt.Fprintln(w)
	}
	w.Flush()
}

func (m *ArrayM) LoadText(filename string) {
	file, err := os.Open(filename)
	if err != nil {
		return
	}
	defer file.Close()

	m.FreeAll()
	scanner := bufio.NewScanner(file)

	for scanner.Scan() {
		line := scanner.Text()
		parts := strings.SplitN(line, ":", 2)
		if len(parts) != 2 {
			continue
		}

		name := strings.TrimSpace(parts[0])
		values := strings.Fields(parts[1])

		m.CreateArray(name, 4)
		for _, v := range values {
			m.PushBack(name, v)
		}
	}
}

func (m *ArrayM) SerializeBinary(w io.Writer) error {
	binary.Write(w, binary.LittleEndian, int32(m.arrayCount))

	for i := 0; i < m.arrayCount; i++ {
		a := m.arrays[i]

		binary.Write(w, binary.LittleEndian, int32(len(a.name)))
		w.Write([]byte(a.name))

		binary.Write(w, binary.LittleEndian, int32(a.size))
		binary.Write(w, binary.LittleEndian, int32(a.capacity))

		for j := 0; j < a.size; j++ {
			binary.Write(w, binary.LittleEndian, int32(len(a.data[j])))
			w.Write([]byte(a.data[j]))
		}
	}
	return nil
}

func (m *ArrayM) DeserializeBinary(r io.Reader) error {
	m.FreeAll()

	var count int32
	binary.Read(r, binary.LittleEndian, &count)

	for i := int32(0); i < count; i++ {
		var nameLen int32
		binary.Read(r, binary.LittleEndian, &nameLen)

		nameBuf := make([]byte, nameLen)
		r.Read(nameBuf)

		var size, cap int32
		binary.Read(r, binary.LittleEndian, &size)
		binary.Read(r, binary.LittleEndian, &cap)

		name := string(nameBuf)
		m.CreateArray(name, int(cap))
		idx := m.findArray(name)

		for j := int32(0); j < size; j++ {
			var vlen int32
			binary.Read(r, binary.LittleEndian, &vlen)

			val := make([]byte, vlen)
			r.Read(val)

			if idx != -1 {
				m.arrays[idx].data[j] = string(val)
				m.arrays[idx].size++
			}
		}
	}
	return nil
}
