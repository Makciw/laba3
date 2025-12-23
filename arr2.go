package main

import (
	"bufio"
	"encoding/binary"
	"fmt"
	"os"
	"strings"
)

const MAX_LISTS = 100

// ===== Узел двусвязного списка =====
type DNode struct {
	Value string
	Next  *DNode
	Prev  *DNode
}

// ===== Один список =====
type NamedList struct {
	Name string
	Head *DNode
	Tail *DNode
}

// ===== Менеджер списков =====
type DoublyLinkedListM struct {
	Lists []NamedList
}

// ===== Конструктор =====
func NewDoublyLinkedListM() *DoublyLinkedListM {
	return &DoublyLinkedListM{
		Lists: make([]NamedList, 0, MAX_LISTS),
	}
}

// ===== Поиск списка =====
func (d *DoublyLinkedListM) find(name string) int {
	for i, l := range d.Lists {
		if l.Name == name {
			return i
		}
	}
	return -1
}

// ===== Создание списка =====
func (d *DoublyLinkedListM) Create(name string) {
	if d.find(name) != -1 {
		fmt.Println("Список уже существует")
		return
	}
	if len(d.Lists) >= MAX_LISTS {
		fmt.Println("Превышен лимит списков")
		return
	}
	d.Lists = append(d.Lists, NamedList{Name: name})
}

// ===== Добавление в голову =====
func (d *DoublyLinkedListM) PushHead(name, value string) {
	i := d.find(name)
	if i == -1 {
		fmt.Println("Список не найден")
		return
	}
	node := &DNode{Value: value, Next: d.Lists[i].Head}
	if d.Lists[i].Head != nil {
		d.Lists[i].Head.Prev = node
	} else {
		d.Lists[i].Tail = node
	}
	d.Lists[i].Head = node
}

// ===== Добавление в хвост =====
func (d *DoublyLinkedListM) PushTail(name, value string) {
	i := d.find(name)
	if i == -1 {
		fmt.Println("Список не найден")
		return
	}
	node := &DNode{Value: value, Prev: d.Lists[i].Tail}
	if d.Lists[i].Tail != nil {
		d.Lists[i].Tail.Next = node
	} else {
		d.Lists[i].Head = node
	}
	d.Lists[i].Tail = node
}

// ===== Удаление значения =====
func (d *DoublyLinkedListM) RemoveValue(name, value string) {
	i := d.find(name)
	if i == -1 {
		fmt.Println("Список не найден")
		return
	}
	cur := d.Lists[i].Head
	for cur != nil && cur.Value != value {
		cur = cur.Next
	}
	if cur == nil {
		fmt.Println("Значение не найдено")
		return
	}
	if cur.Prev != nil {
		cur.Prev.Next = cur.Next
	} else {
		d.Lists[i].Head = cur.Next
	}
	if cur.Next != nil {
		cur.Next.Prev = cur.Prev
	} else {
		d.Lists[i].Tail = cur.Prev
	}
}

// ===== Печать =====
func (d *DoublyLinkedListM) Print(name string) {
	i := d.find(name)
	if i == -1 {
		fmt.Println("Список не найден")
		return
	}
	fmt.Printf("Список \"%s\": ", name)
	cur := d.Lists[i].Head
	for cur != nil {
		fmt.Print(cur.Value, " ")
		cur = cur.Next
	}
	fmt.Println()
}

// ===== Печать в обратном порядке =====
func (d *DoublyLinkedListM) PrintReverse(name string) {
	i := d.find(name)
	if i == -1 {
		fmt.Println("Список не найден")
		return
	}
	fmt.Printf("Список \"%s\" (reverse): ", name)
	cur := d.Lists[i].Tail
	for cur != nil {
		fmt.Print(cur.Value, " ")
		cur = cur.Prev
	}
	fmt.Println()
}

// ===== Сохранение в текст =====
func (d *DoublyLinkedListM) SaveText(filename string) {
	file, _ := os.Create(filename)
	defer file.Close()

	w := bufio.NewWriter(file)
	for _, l := range d.Lists {
		fmt.Fprintf(w, "%s : ", l.Name)
		cur := l.Head
		for cur != nil {
			fmt.Fprint(w, cur.Value)
			if cur.Next != nil {
				fmt.Fprint(w, " ")
			}
			cur = cur.Next
		}
		fmt.Fprintln(w)
	}
	w.Flush()
}

// ===== Загрузка из текста =====
func (d *DoublyLinkedListM) LoadText(filename string) {
	file, _ := os.Open(filename)
	defer file.Close()

	d.Lists = nil
	sc := bufio.NewScanner(file)
	for sc.Scan() {
		line := sc.Text()
		parts := strings.SplitN(line, ":", 2)
		if len(parts) != 2 {
			continue
		}
		name := strings.TrimSpace(parts[0])
		values := strings.Fields(parts[1])

		d.Create(name)
		for _, v := range values {
			d.PushTail(name, v)
		}
	}
}

// ===== Бинарная сериализация =====
func (d *DoublyLinkedListM) SaveBinary(filename string) {
	file, _ := os.Create(filename)
	defer file.Close()

	binary.Write(file, binary.LittleEndian, int32(len(d.Lists)))
	for _, l := range d.Lists {
		binary.Write(file, binary.LittleEndian, int32(len(l.Name)))
		file.Write([]byte(l.Name))

		count := int32(0)
		for cur := l.Head; cur != nil; cur = cur.Next {
			count++
		}
		binary.Write(file, binary.LittleEndian, count)

		for cur := l.Head; cur != nil; cur = cur.Next {
			binary.Write(file, binary.LittleEndian, int32(len(cur.Value)))
			file.Write([]byte(cur.Value))
		}
	}
}

// ===== Бинарная десериализация =====
func (d *DoublyLinkedListM) LoadBinary(filename string) {
	file, _ := os.Open(filename)
	defer file.Close()

	d.Lists = nil
	var listCount int32
	binary.Read(file, binary.LittleEndian, &listCount)

	for i := int32(0); i < listCount; i++ {
		var nameLen int32
		binary.Read(file, binary.LittleEndian, &nameLen)
		name := make([]byte, nameLen)
		file.Read(name)

		d.Create(string(name))

		var count int32
		binary.Read(file, binary.LittleEndian, &count)

		for j := int32(0); j < count; j++ {
			var vLen int32
			binary.Read(file, binary.LittleEndian, &vLen)
			val := make([]byte, vLen)
			file.Read(val)
			d.PushTail(string(name), string(val))
		}
	}
}
