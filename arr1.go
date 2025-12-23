package main

import (
	"bufio"
	"encoding/binary"
	"fmt"
	"io"
	"strconv"
	"strings"
)

const maxLists = 100

/* ================== class Node ================== */

type node struct {
	value string
	next  *node
}

/* ================== class LinkedList ================== */

type linkedList struct {
	name string
	head *node
}

/* ================== class LinkedListM ================== */

type LinkedListM struct {
	lists     [maxLists]linkedList
	listCount int
}

/* ===== constructor ===== */

func NewLinkedListM() *LinkedListM {
	return &LinkedListM{}
}

/* ===== private methods ===== */

func (m *LinkedListM) findL(name string) int {
	for i := 0; i < m.listCount; i++ {
		if m.lists[i].name == name {
			return i
		}
	}
	return -1
}

/* ===== public API ===== */

func (m *LinkedListM) CreateList(name string) {
	if m.findL(name) != -1 {
		fmt.Println("Список уже существует")
		return
	}
	if m.listCount >= maxLists {
		fmt.Println("Достигнут максимум списков")
		return
	}
	m.lists[m.listCount] = linkedList{name: name}
	m.listCount++
}

func (m *LinkedListM) PushHead(name, value string) {
	idx := m.findL(name)
	if idx == -1 {
		return
	}
	m.lists[idx].head = &node{value: value, next: m.lists[idx].head}
}

func (m *LinkedListM) PushTail(name, value string) {
	idx := m.findL(name)
	if idx == -1 {
		return
	}

	n := &node{value: value}
	if m.lists[idx].head == nil {
		m.lists[idx].head = n
		return
	}

	cur := m.lists[idx].head
	for cur.next != nil {
		cur = cur.next
	}
	cur.next = n
}

func (m *LinkedListM) InsertAfter(name, after, value string) {
	idx := m.findL(name)
	if idx == -1 {
		return
	}

	cur := m.lists[idx].head
	for cur != nil && cur.value != after {
		cur = cur.next
	}
	if cur == nil {
		return
	}
	cur.next = &node{value: value, next: cur.next}
}

func (m *LinkedListM) InsertBefore(name, before, value string) {
	idx := m.findL(name)
	if idx == -1 {
		return
	}

	var prev *node
	cur := m.lists[idx].head

	for cur != nil && cur.value != before {
		prev = cur
		cur = cur.next
	}
	if cur == nil {
		return
	}

	n := &node{value: value, next: cur}
	if prev == nil {
		m.lists[idx].head = n
	} else {
		prev.next = n
	}
}

func (m *LinkedListM) RemoveValue(name, value string) {
	idx := m.findL(name)
	if idx == -1 {
		return
	}

	var prev *node
	cur := m.lists[idx].head

	for cur != nil && cur.value != value {
		prev = cur
		cur = cur.next
	}
	if cur == nil {
		return
	}

	if prev == nil {
		m.lists[idx].head = cur.next
	} else {
		prev.next = cur.next
	}
}

func (m *LinkedListM) DeleteHead(name string) {
	idx := m.findL(name)
	if idx == -1 || m.lists[idx].head == nil {
		return
	}
	m.lists[idx].head = m.lists[idx].head.next
}

func (m *LinkedListM) DeleteTail(name string) {
	idx := m.findL(name)
	if idx == -1 {
		return
	}

	head := m.lists[idx].head
	if head == nil {
		return
	}
	if head.next == nil {
		m.lists[idx].head = nil
		return
	}

	prev := head
	cur := head.next
	for cur.next != nil {
		prev = cur
		cur = cur.next
	}
	prev.next = nil
}

func (m *LinkedListM) FindValue(name, value string) int {
	idx := m.findL(name)
	if idx == -1 {
		return -1
	}

	pos := 0
	cur := m.lists[idx].head
	for cur != nil {
		if cur.value == value {
			return pos
		}
		cur = cur.next
		pos++
	}
	return -1
}

/* ===== free ===== */

func (m *LinkedListM) FreeL() {
	for i := 0; i < m.listCount; i++ {
		m.lists[i].head = nil
	}
	m.listCount = 0
}

/* ================== TEXT SERIALIZATION ================== */

func iscape(s string) string {
	replacer := strings.NewReplacer(
		"\\", "\\\\",
		"\n", "\\n",
		"\t", "\\t",
		"\r", "\\r",
	)
	return replacer.Replace(s)
}

func uniscape(s string) string {
	var b strings.Builder
	esc := false

	for _, c := range s {
		if esc {
			switch c {
			case 'n':
				b.WriteRune('\n')
			case 't':
				b.WriteRune('\t')
			case 'r':
				b.WriteRune('\r')
			case '\\':
				b.WriteRune('\\')
			default:
				b.WriteRune(c)
			}
			esc = false
		} else if c == '\\' {
			esc = true
		} else {
			b.WriteRune(c)
		}
	}
	return b.String()
}

func (m *LinkedListM) SerializeText(w io.Writer) {
	fmt.Fprintln(w, m.listCount)

	for i := 0; i < m.listCount; i++ {
		fmt.Fprintln(w, m.lists[i].name)

		count := 0
		for cur := m.lists[i].head; cur != nil; cur = cur.next {
			count++
		}
		fmt.Fprintln(w, count)

		for cur := m.lists[i].head; cur != nil; cur = cur.next {
			fmt.Fprintln(w, escape(cur.value))
		}
	}
}

func (m *LinkedListM) DeserializeText(r io.Reader) {
	m.FreeL()

	sc := bufio.NewScanner(r)
	if !sc.Scan() {
		return
	}
	count, _ := strconv.Atoi(sc.Text())

	for i := 0; i < count; i++ {
		sc.Scan()
		name := sc.Text()

		sc.Scan()
		nodeCount, _ := strconv.Atoi(sc.Text())

		m.CreateList(name)
		for j := 0; j < nodeCount; j++ {
			sc.Scan()
			m.PushTail(name, unescape(sc.Text()))
		}
	}
}

/* ================== BINARY SERIALIZATION ================== */

func (m *LinkedListM) SerializeBinary(w io.Writer) {
	binary.Write(w, binary.LittleEndian, int32(m.listCount))

	for i := 0; i < m.listCount; i++ {
		name := m.lists[i].name
		binary.Write(w, binary.LittleEndian, int32(len(name)))
		w.Write([]byte(name))

		count := 0
		for cur := m.lists[i].head; cur != nil; cur = cur.next {
			count++
		}
		binary.Write(w, binary.LittleEndian, int32(count))

		for cur := m.lists[i].head; cur != nil; cur = cur.next {
			binary.Write(w, binary.LittleEndian, int32(len(cur.value)))
			w.Write([]byte(cur.value))
		}
	}
}

func (m *LinkedListM) DeserializeBinary(r io.Reader) {
	m.FreeL()

	var count int32
	binary.Read(r, binary.LittleEndian, &count)

	for i := int32(0); i < count; i++ {
		var nameLen int32
		binary.Read(r, binary.LittleEndian, &nameLen)

		nameBuf := make([]byte, nameLen)
		r.Read(nameBuf)

		var nodeCount int32
		binary.Read(r, binary.LittleEndian, &nodeCount)

		name := string(nameBuf)
		m.CreateList(name)

		for j := int32(0); j < nodeCount; j++ {
			var vlen int32
			binary.Read(r, binary.LittleEndian, &vlen)

			val := make([]byte, vlen)
			r.Read(val)

			m.PushTail(name, string(val))
		}
	}
}
