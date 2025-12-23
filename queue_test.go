package main

import (
	"bytes"
	"testing"
)

func TestQueueM_CreatePushPop(t *testing.T) {
	qm := NewQueueM()

	qm.CreateQueue("q1")
	if qm.queueCount != 1 {
		t.Fatalf("Expected queueCount 1, got %d", qm.queueCount)
	}

	qm.PushQueue("q1", 10)
	qm.PushQueue("q1", 20)

	val, ok := qm.PopQueue("q1")
	if !ok || val != "10" {
		t.Fatalf("Expected 10, got %s", val)
	}

	val, ok = qm.PopQueue("q1")
	if !ok || val != "20" {
		t.Fatalf("Expected 20, got %s", val)
	}

	_, ok = qm.PopQueue("q1")
	if ok {
		t.Fatalf("Expected empty queue")
	}
}

func TestQueueM_FullQueue(t *testing.T) {
	qm := NewQueueM()
	qm.CreateQueue("fullQ")

	for i := 0; i < MAX_SIZE; i++ {
		qm.PushQueue("fullQ", i)
	}

	// Попытка добавить больше MAX_SIZE
	qm.PushQueue("fullQ", 999)
	if qm.queues[0].size != MAX_SIZE {
		t.Fatalf("Queue size exceeded MAX_SIZE")
	}
}

func TestQueueM_TextSerialization(t *testing.T) {
	qm := NewQueueM()
	qm.CreateQueue("qtxt")
	qm.PushQueue("qtxt", 1)
	qm.PushQueue("qtxt", 2)

	var buf bytes.Buffer
	qm.SerializeText(&buf)

	qm2 := NewQueueM()
	qm2.DeserializeText(&buf)

	if qm2.queueCount != 1 {
		t.Fatalf("Expected 1 queue, got %d", qm2.queueCount)
	}

	val, _ := qm2.PopQueue("qtxt")
	if val != "1" {
		t.Fatalf("Expected 1, got %s", val)
	}
	val, _ = qm2.PopQueue("qtxt")
	if val != "2" {
		t.Fatalf("Expected 2, got %s", val)
	}
}

func TestQueueM_BinarySerialization(t *testing.T) {
	qm := NewQueueM()
	qm.CreateQueue("qbin")
	qm.PushQueue("qbin", 5)
	qm.PushQueue("qbin", 10)

	var buf bytes.Buffer
	qm.SerializeBinary(&buf)

	qm2 := NewQueueM()
	qm2.DeserializeBinary(&buf)

	if qm2.queueCount != 1 {
		t.Fatalf("Expected 1 queue, got %d", qm2.queueCount)
	}

	val, _ := qm2.PopQueue("qbin")
	if val != "5" {
		t.Fatalf("Expected 5, got %s", val)
	}
	val, _ = qm2.PopQueue("qbin")
	if val != "10" {
		t.Fatalf("Expected 10, got %s", val)
	}
}

func TestQueueM_FindQueue(t *testing.T) {
	qm := NewQueueM()
	idx := qm.findQueue("nonexistent")
	if idx != -1 {
		t.Fatalf("Expected -1 for non-existent queue")
	}
	qm.CreateQueue("q1")
	idx = qm.findQueue("q1")
	if idx != 0 {
		t.Fatalf("Expected index 0, got %d", idx)
	}
}

func TestQueueM_FreeAllQueues(t *testing.T) {
	qm := NewQueueM()
	qm.CreateQueue("q1")
	qm.CreateQueue("q2")
	if qm.queueCount != 2 {
		t.Fatalf("Expected 2 queues")
	}
	qm.FreeAllQueues()
	if qm.queueCount != 0 {
		t.Fatalf("Expected 0 queues after FreeAllQueues")
	}
}
