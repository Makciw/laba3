package main

import (
	"bytes"
	"testing"
)

func TestHashTable_InsertSearchRemove(t *testing.T) {
	h := NewHashTable(4)

	h.Insert("key1", "val1")
	h.Insert("key2", "val2")
	h.Insert("key3", "val3")

	if h.Size() != 3 {
		t.Fatalf("Expected size 3, got %d", h.Size())
	}

	v, ok := h.Search("key2")
	if !ok || v != "val2" {
		t.Fatalf("Search failed for key2")
	}

	h.Remove("key2")
	if h.Size() != 2 {
		t.Fatalf("Remove failed, size expected 2")
	}

	_, ok = h.Search("key2")
	if ok {
		t.Fatalf("Removed key2 still found")
	}

	h.Remove("keyX") // non-existent key
}

func TestHashTable_Rehash(t *testing.T) {
	h := NewHashTable(2)
	h.Insert("a", "1")
	h.Insert("b", "2")
	h.Insert("c", "3") // should trigger rehash

	if h.Capacity() <= 2 {
		t.Fatalf("Rehash not triggered")
	}

	for _, k := range []string{"a", "b", "c"} {
		if _, ok := h.Search(k); !ok {
			t.Fatalf("Key %s not found after rehash", k)
		}
	}
}

func TestHashTable_TextSerialization(t *testing.T) {
	h := NewHashTable(4)
	h.Insert("k1", "v1")
	h.Insert("k2", "v2")

	var buf bytes.Buffer
	h.SerializeText(&buf)

	h2 := NewHashTable(1)
	h2.DeserializeText(&buf)

	if h2.Size() != 2 {
		t.Fatalf("DeserializeText failed, expected size 2")
	}
	v, _ := h2.Search("k1")
	if v != "v1" {
		t.Fatalf("DeserializeText failed for k1")
	}
	v, _ = h2.Search("k2")
	if v != "v2" {
		t.Fatalf("DeserializeText failed for k2")
	}
}

func TestHashTable_BinarySerialization(t *testing.T) {
	h := NewHashTable(4)
	h.Insert("keyA", "valA")
	h.Insert("keyB", "valB")

	var buf bytes.Buffer
	h.SerializeBinary(&buf)

	h2 := NewHashTable(1)
	h2.DeserializeBinary(&buf)

	if h2.Size() != 2 {
		t.Fatalf("DeserializeBinary failed, expected size 2")
	}
	v, _ := h2.Search("keyA")
	if v != "valA" {
		t.Fatalf("DeserializeBinary failed for keyA")
	}
	v, _ = h2.Search("keyB")
	if v != "valB" {
		t.Fatalf("DeserializeBinary failed for keyB")
	}
}

func TestHashTable_IsEmpty(t *testing.T) {
	h := NewHashTable(2)
	if !h.IsEmpty() {
		t.Fatalf("Expected empty hash table")
	}
	h.Insert("x", "1")
	if h.IsEmpty() {
		t.Fatalf("Expected non-empty hash table")
	}
}
