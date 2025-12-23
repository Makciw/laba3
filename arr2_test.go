package main

import (
	"strconv"
	"os"
	"testing"
)

func TestDoublyLinkedListM_BasicOperations(t *testing.T) {
	d := NewDoublyLinkedListM()
	d.Create("list1")
	if len(d.Lists) != 1 {
		t.Fatalf("Expected 1 list, got %d", len(d.Lists))
	}

	d.PushHead("list1", "a")
	d.PushTail("list1", "b")
	d.PushTail("list1", "c")

	if d.Lists[0].Head.Value != "a" || d.Lists[0].Tail.Value != "c" {
		t.Fatalf("Head/Tail values incorrect")
	}

	d.RemoveValue("list1", "b")
	if d.Lists[0].Head.Next.Value != "c" {
		t.Fatalf("RemoveValue failed")
	}

	d.RemoveValue("list1", "a")
	if d.Lists[0].Head.Value != "c" {
		t.Fatalf("RemoveValue head failed")
	}

	d.RemoveValue("list1", "c")
	if d.Lists[0].Head != nil || d.Lists[0].Tail != nil {
		t.Fatalf("RemoveValue tail failed")
	}
}

func TestDoublyLinkedListM_Print(t *testing.T) {
	d := NewDoublyLinkedListM()
	d.Create("list1")
	d.PushTail("list1", "x")
	d.PushTail("list1", "y")
	d.PushTail("list1", "z")

	d.Print("list1")
	d.PrintReverse("list1")
	d.Print("nonexistent")
	d.PrintReverse("nonexistent")
}

func TestDoublyLinkedListM_TextSerialization(t *testing.T) {
	d := NewDoublyLinkedListM()
	d.Create("list1")
	d.PushTail("list1", "x")
	d.PushTail("list1", "y")

	file := "test_text.txt"
	d.SaveText(file)
	defer os.Remove(file)

	d2 := NewDoublyLinkedListM()
	d2.LoadText(file)
	if len(d2.Lists) != 1 || d2.Lists[0].Head.Value != "x" || d2.Lists[0].Tail.Value != "y" {
		t.Fatalf("Text serialization failed")
	}
}

func TestDoublyLinkedListM_BinarySerialization(t *testing.T) {
	d := NewDoublyLinkedListM()
	d.Create("list1")
	d.PushTail("list1", "a")
	d.PushTail("list1", "b")

	file := "test_bin.dat"
	d.SaveBinary(file)
	defer os.Remove(file)

	d2 := NewDoublyLinkedListM()
	d2.LoadBinary(file)
	if len(d2.Lists) != 1 || d2.Lists[0].Head.Value != "a" || d2.Lists[0].Tail.Value != "b" {
		t.Fatalf("Binary serialization failed")
	}
}

func TestDoublyLinkedListM_EdgeCases(t *testing.T) {
	d := NewDoublyLinkedListM()
	d.PushHead("none", "x")
	d.PushTail("none", "y")
	d.RemoveValue("none", "x")
	d.Create("list1")
	for i := 0; i < MAX_LISTS; i++ {
		d.Create("list" + strconv.Itoa(i))
	}
}
