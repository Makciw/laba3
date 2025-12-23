package main

import (
	"bufio"
	"encoding/binary"
	"fmt"
	"io"
)

const (
	MAX_QUEUES = 50
	MAX_SIZE   = 100
)

// ===== Очередь =====
type Queue struct {
	name  string
	data  [MAX_SIZE]int
	front int
	rear  int
	size  int
}

// ===== Менеджер очередей =====
type QueueM struct {
	queues     [MAX_QUEUES]Queue
	queueCount int
}

// ===== Конструктор =====
func NewQueueM() *QueueM {
	qm := &QueueM{}
	for i := 0; i < MAX_QUEUES; i++ {
		qm.queues[i].front = 0
		qm.queues[i].rear = -1
		qm.queues[i].size = 0
	}
	return qm
}

// ===== Поиск очереди =====
func (q *QueueM) findQueue(name string) int {
	for i := 0; i < q.queueCount; i++ {
		if q.queues[i].name == name {
			return i
		}
	}
	return -1
}

// ===== Создание =====
func (q *QueueM) CreateQueue(name string) {
	if q.findQueue(name) != -1 {
		fmt.Println("Очередь уже существует")
		return
	}
	if q.queueCount >= MAX_QUEUES {
		fmt.Println("Достигнут максимум очередей")
		return
	}

	q.queues[q.queueCount] = Queue{
		name:  name,
		front: 0,
		rear:  -1,
		size:  0,
	}
	q.queueCount++
}

// ===== Добавление =====
func (q *QueueM) PushQueue(name string, value int) {
	idx := q.findQueue(name)
	if idx == -1 {
		fmt.Println("Очередь не найдена")
		return
	}
	if q.queues[idx].size >= MAX_SIZE {
		fmt.Println("Очередь переполнена")
		return
	}

	q.queues[idx].rear = (q.queues[idx].rear + 1) % MAX_SIZE
	q.queues[idx].data[q.queues[idx].rear] = value
	q.queues[idx].size++
}

// ===== Извлечение =====
func (q *QueueM) PopQueue(name string) (string, bool) {
	idx := q.findQueue(name)
	if idx == -1 {
		fmt.Println("Очередь не найдена")
		return "", false
	}
	if q.queues[idx].size == 0 {
		fmt.Println("Очередь пуста")
		return "", false
	}

	value := q.queues[idx].data[q.queues[idx].front]
	q.queues[idx].front = (q.queues[idx].front + 1) % MAX_SIZE
	q.queues[idx].size--

	return fmt.Sprint(value), true
}

// ===== Очистка =====
func (q *QueueM) FreeAllQueues() {
	q.queueCount = 0
}

// ================= TEXT SERIALIZATION =================

func (q *QueueM) SerializeText(out io.Writer) {
	w := bufio.NewWriter(out)
	fmt.Fprintln(w, q.queueCount)

	for i := 0; i < q.queueCount; i++ {
		fmt.Fprintln(w, q.queues[i].name)
		fmt.Fprintf(w, "%d %d %d\n",
			q.queues[i].size,
			q.queues[i].front,
			q.queues[i].rear)

		for j := 0; j < q.queues[i].size; j++ {
			index := (q.queues[i].front + j) % MAX_SIZE
			fmt.Fprint(w, q.queues[i].data[index])
			if j < q.queues[i].size-1 {
				fmt.Fprint(w, " ")
			}
		}
		fmt.Fprintln(w)
	}
	w.Flush()
}

func (q *QueueM) DeserializeText(in io.Reader) {
	q.FreeAllQueues()

	r := bufio.NewReader(in)
	fmt.Fscan(r, &q.queueCount)
	r.ReadString('\n')

	for i := 0; i < q.queueCount; i++ {
		fmt.Fscan(r, &q.queues[i].name)
		fmt.Fscan(r,
			&q.queues[i].size,
			&q.queues[i].front,
			&q.queues[i].rear)

		for j := 0; j < q.queues[i].size; j++ {
			var value int
			fmt.Fscan(r, &value)
			index := (q.queues[i].front + j) % MAX_SIZE
			q.queues[i].data[index] = value
		}
	}
}

// ================= BINARY SERIALIZATION =================

func (q *QueueM) SerializeBinary(out io.Writer) {
	binary.Write(out, binary.LittleEndian, int32(q.queueCount))

	for i := 0; i < q.queueCount; i++ {
		nameLen := int32(len(q.queues[i].name))
		binary.Write(out, binary.LittleEndian, nameLen)
		out.Write([]byte(q.queues[i].name))

		binary.Write(out, binary.LittleEndian, int32(q.queues[i].size))
		binary.Write(out, binary.LittleEndian, int32(q.queues[i].front))
		binary.Write(out, binary.LittleEndian, int32(q.queues[i].rear))

		for j := 0; j < q.queues[i].size; j++ {
			index := (q.queues[i].front + j) % MAX_SIZE
			binary.Write(out, binary.LittleEndian, int32(q.queues[i].data[index]))
		}
	}
}

func (q *QueueM) DeserializeBinary(in io.Reader) {
	q.FreeAllQueues()

	var count int32
	binary.Read(in, binary.LittleEndian, &count)
	q.queueCount = int(count)

	for i := 0; i < q.queueCount; i++ {
		var nameLen int32
		binary.Read(in, binary.LittleEndian, &nameLen)
		name := make([]byte, nameLen)
		in.Read(name)
		q.queues[i].name = string(name)

		var size int32
		var front int32
		var rear int32

		binary.Read(in, binary.LittleEndian, &size)
		binary.Read(in, binary.LittleEndian, &front)
		binary.Read(in, binary.LittleEndian, &rear)

		q.queues[i].size = int(size)
		q.queues[i].front = int(front)
		q.queues[i].rear = int(rear)

		for j := 0; j < q.queues[i].size; j++ {
			var value int32
			binary.Read(in, binary.LittleEndian, &value)
			index := (q.queues[i].front + j) % MAX_SIZE
			q.queues[i].data[index] = int(value)
		}
	}
}
