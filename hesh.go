package main

import (
	"bufio"
	"encoding/binary"
	"fmt"
	"io"
	"strings"
)

// ===== Узел =====
type HashNode struct {
	Key   string
	Value string
}

// ===== Хеш-таблица =====
type HashTable struct {
	table    [][]HashNode
	capacity int
	size     int
}

// ===== Конструктор =====
func NewHashTable(initialCapacity int) *HashTable {
	return &HashTable{
		table:    make([][]HashNode, initialCapacity),
		capacity: initialCapacity,
		size:     0,
	}
}

// ===== Хеш-функция =====
func (h *HashTable) hashFunction(key string) int {
	hash := 0
	for _, c := range key {
		hash = (hash*31 + int(c)) % h.capacity
	}
	return hash
}

// ===== Рехеширование =====
func (h *HashTable) rehash() {
	newCapacity := h.capacity * 2
	newTable := make([][]HashNode, newCapacity)

	for _, bucket := range h.table {
		for _, node := range bucket {
			hash := 0
			for _, c := range node.Key {
				hash = (hash*31 + int(c)) % newCapacity
			}
			newTable[hash] = append(newTable[hash], node)
		}
	}

	h.table = newTable
	h.capacity = newCapacity
}

// ===== Вставка =====
func (h *HashTable) Insert(key, value string) {
	if float64(h.size)/float64(h.capacity) > 0.7 {
		h.rehash()
	}

	index := h.hashFunction(key)

	for i := range h.table[index] {
		if h.table[index][i].Key == key {
			h.table[index][i].Value = value
			return
		}
	}

	h.table[index] = append(h.table[index], HashNode{key, value})
	h.size++
}

// ===== Удаление =====
func (h *HashTable) Remove(key string) bool {
	index := h.hashFunction(key)

	bucket := h.table[index]
	for i, node := range bucket {
		if node.Key == key {
			h.table[index] = append(bucket[:i], bucket[i+1:]...)
			h.size--
			return true
		}
	}
	return false
}

// ===== Поиск =====
func (h *HashTable) Search(key string) (string, bool) {
	index := h.hashFunction(key)

	for _, node := range h.table[index] {
		if node.Key == key {
			return node.Value, true
		}
	}
	return "", false
}

// ===== Состояние =====
func (h *HashTable) IsEmpty() bool { return h.size == 0 }
func (h *HashTable) Size() int    { return h.size }
func (h *HashTable) Capacity() int {
	return h.capacity
}

// ================= TEXT SERIALIZATION =================

func escape(s string) string {
	r := ""
	for _, c := range s {
		switch c {
		case '\n':
			r += "\\n"
		case '\t':
			r += "\\t"
		case '\\':
			r += "\\\\"
		default:
			r += string(c)
		}
	}
	return r
}

func unescape(s string) string {
	r := ""
	for i := 0; i < len(s); i++ {
		if s[i] == '\\' && i+1 < len(s) {
			switch s[i+1] {
			case 'n':
				r += "\n"
				i++
			case 't':
				r += "\t"
				i++
			case '\\':
				r += "\\"
				i++
			default:
				r += string(s[i])
			}
		} else {
			r += string(s[i])
		}
	}
	return r
}

func (h *HashTable) SerializeText(out io.Writer) {
	w := bufio.NewWriter(out)
	fmt.Fprintln(w, h.size)
	fmt.Fprintln(w, h.capacity)

	for _, bucket := range h.table {
		for _, node := range bucket {
			fmt.Fprintf(w, "%s\t%s\n",
				escape(node.Key),
				escape(node.Value))
		}
	}
	w.Flush()
}

func (h *HashTable) DeserializeText(in io.Reader) {
	h.table = nil
	h.size = 0

	r := bufio.NewReader(in)
	var size, capacity int
	fmt.Fscan(r, &size)
	fmt.Fscan(r, &capacity)
	r.ReadString('\n') // сбросим остаток строки после capacity

	h.table = make([][]HashNode, capacity)
	h.capacity = capacity

	for i := 0; i < size; i++ {
		line, err := r.ReadString('\n')
		if err != nil && err != io.EOF {
			fmt.Println("Ошибка чтения строки:", err)
			break
		}
		line = strings.TrimRight(line, "\r\n")
		if len(line) == 0 {
			continue
		}

		sep := strings.Index(line, "\t")
		if sep == -1 {
			fmt.Println("Строка без разделителя:", line)
			continue
		}

		key := unescape(line[:sep])
		val := unescape(line[sep+1:])
		h.table[h.hashFunction(key)] = append(h.table[h.hashFunction(key)], HashNode{Key: key, Value: val})
		h.size++
	}
}

// ================= BINARY SERIALIZATION =================

func (h *HashTable) SerializeBinary(out io.Writer) {
	binary.Write(out, binary.LittleEndian, int32(h.size))
	binary.Write(out, binary.LittleEndian, int32(h.capacity))

	for _, bucket := range h.table {
		for _, node := range bucket {
			binary.Write(out, binary.LittleEndian, int32(len(node.Key)))
			out.Write([]byte(node.Key))

			binary.Write(out, binary.LittleEndian, int32(len(node.Value)))
			out.Write([]byte(node.Value))
		}
	}
}

func (h *HashTable) DeserializeBinary(in io.Reader) {
	h.table = nil
	h.size = 0

	var size, capacity int32
	binary.Read(in, binary.LittleEndian, &size)
	binary.Read(in, binary.LittleEndian, &capacity)

	h.capacity = int(capacity)
	h.table = make([][]HashNode, h.capacity)

	for i := int32(0); i < size; i++ {
		var klen int32
		binary.Read(in, binary.LittleEndian, &klen)
		key := make([]byte, klen)
		in.Read(key)

		var vlen int32
		binary.Read(in, binary.LittleEndian, &vlen)
		val := make([]byte, vlen)
		in.Read(val)

		h.Insert(string(key), string(val))
	}
}
