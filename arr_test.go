package main

import (
	"bytes"
	"os"
	"testing"
)

func TestArrayM_CreatePushGetSet(t *testing.T) {
	m := NewArrayM()
	m.CreateArray("arr1", 2)
	m.PushBack("arr1", "a")
	m.PushBack("arr1", "b")
	if m.Length("arr1") != 2 {
		t.Errorf("expected length 2, got %d", m.Length("arr1"))
	}

	m.Set("arr1", 1, "c")
	val := m.Get("arr1", 1)
	if val != "c" {
		t.Errorf("expected value 'c', got '%s'", val)
	}

	m.Insert("arr1", 1, "x")
	if m.Get("arr1", 1) != "x" || m.Get("arr1", 2) != "c" {
		t.Errorf("Insert failed")
	}

	m.Remove("arr1", 1)
	if m.Get("arr1", 1) != "c" {
		t.Errorf("Remove failed")
	}
}

func TestArrayM_InvalidOperations(t *testing.T) {
	m := NewArrayM()
	m.CreateArray("arr1", 2)
	m.PushBack("arr1", "a")

	if m.Get("arr1", -1) != "" {
		t.Errorf("Get negative index should return empty")
	}
	m.Set("arr1", -1, "x")
	m.Remove("arr1", 5)
	if m.Length("nonexistent") != -1 {
		t.Errorf("Length of nonexistent array should be -1")
	}
}

func TestArrayM_Grow(t *testing.T) {
	m := NewArrayM()
	m.CreateArray("arr1", 2)
	m.PushBack("arr1", "a")
	m.PushBack("arr1", "b")
	m.PushBack("arr1", "c")
	if m.Length("arr1") != 3 {
		t.Errorf("expected length 3 after grow, got %d", m.Length("arr1"))
	}
}

func TestArrayM_FreeAll(t *testing.T) {
	m := NewArrayM()
	m.CreateArray("arr1", 2)
	m.PushBack("arr1", "a")
	m.FreeAll()
	if m.arrayCount != 0 {
		t.Errorf("FreeAll failed")
	}
}

func TestArrayM_TextSerialization(t *testing.T) {
	m := NewArrayM()
	m.CreateArray("arr1", 4)
	m.PushBack("arr1", "x")
	m.PushBack("arr1", "y")

	filename := "test_array.txt"
	m.SaveText(filename)
	defer os.Remove(filename)

	m2 := NewArrayM()
	m2.LoadText(filename)

	if m2.Length("arr1") != 2 || m2.Get("arr1", 0) != "x" || m2.Get("arr1", 1) != "y" {
		t.Errorf("Text serialization failed")
	}
}

func TestArrayM_BinarySerialization(t *testing.T) {
	m := NewArrayM()
	m.CreateArray("arr1", 2)
	m.PushBack("arr1", "foo")
	m.PushBack("arr1", "bar")

	var buf bytes.Buffer
	if err := m.SerializeBinary(&buf); err != nil {
		t.Fatalf("SerializeBinary failed: %v", err)
	}

	m2 := NewArrayM()
	if err := m2.DeserializeBinary(&buf); err != nil {
		t.Fatalf("DeserializeBinary failed: %v", err)
	}

	if m2.Length("arr1") != 2 || m2.Get("arr1", 0) != "foo" || m2.Get("arr1", 1) != "bar" {
		t.Errorf("Binary serialization failed")
	}
}

func TestArrayM_InsertRemoveEdgeCases(t *testing.T) {
	m := NewArrayM()
	m.CreateArray("arr1", 1)
	m.PushBack("arr1", "a")
	m.Insert("arr1", 0, "b")
	if m.Get("arr1", 0) != "b" || m.Get("arr1", 1) != "a" {
		t.Errorf("Insert at start failed")
	}
	m.Remove("arr1", 0)
	if m.Get("arr1", 0) != "a" {
		t.Errorf("Remove at start failed")
	}
}
