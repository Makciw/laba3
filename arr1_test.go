package main

import (
	"bytes"
	"testing"
)

func TestLinkedListM_CRUD(t *testing.T) {
	m := NewLinkedListM()
	m.CreateList("list1")
	if m.listCount != 1 {
		t.Errorf("expected listCount 1, got %d", m.listCount)
	}

	m.PushHead("list1", "a")
	m.PushTail("list1", "b")
	m.PushTail("list1", "c")

	expected := []string{"a", "b", "c"}
	cur := m.lists[0].head
	for i, val := range expected {
		if cur == nil || cur.value != val {
			t.Errorf("expected %s at position %d, got %v", val, i, cur)
		}
		if cur != nil {
			cur = cur.next
		}
	}
	pos := m.FindValue("list1", "b")
	if pos != 1 {
		t.Errorf("expected position 1 for 'b', got %d", pos)
	}
}

func TestLinkedListM_InsertBeforeAfter(t *testing.T) {
	m := NewLinkedListM()
	m.CreateList("list1")
	m.PushTail("list1", "a")
	m.PushTail("list1", "b")
	m.PushTail("list1", "c")

	m.InsertAfter("list1", "b", "x")
	m.InsertBefore("list1", "a", "y")

	expected := []string{"y", "a", "b", "x", "c"}
	cur := m.lists[0].head
	for i, val := range expected {
		if cur == nil || cur.value != val {
			t.Errorf("expected %s at %d, got %v", val, i, cur)
		}
		if cur != nil {
			cur = cur.next
		}
	}
}

func TestLinkedListM_DeleteHeadTailRemove(t *testing.T) {
	m := NewLinkedListM()
	m.CreateList("list1")
	m.PushTail("list1", "a")
	m.PushTail("list1", "b")
	m.PushTail("list1", "c")
	m.PushTail("list1", "d")

	m.DeleteHead("list1")
	m.DeleteTail("list1")
	m.RemoveValue("list1", "b")

	expected := []string{"c"}
	cur := m.lists[0].head
	for i, val := range expected {
		if cur == nil || cur.value != val {
			t.Errorf("expected %s at %d, got %v", val, i, cur)
		}
		if cur != nil {
			cur = cur.next
		}
	}
}

func TestLinkedListM_FreeL(t *testing.T) {
	m := NewLinkedListM()
	m.CreateList("list1")
	m.PushTail("list1", "a")
	m.FreeL()
	if m.listCount != 0 {
		t.Errorf("expected listCount 0 after FreeL, got %d", m.listCount)
	}
}

func TestLinkedListM_TextSerialization(t *testing.T) {
	m := NewLinkedListM()
	m.CreateList("list1")
	m.PushTail("list1", "a")
	m.PushTail("list1", "b")
	m.CreateList("list2")
	m.PushTail("list2", "x")
	m.PushTail("list2", "y")

	var buf bytes.Buffer
	m.SerializeText(&buf)
	serialized := buf.String()

	m2 := NewLinkedListM()
	m2.DeserializeText(&buf)

	if m2.listCount != 2 {
		t.Errorf("expected 2 lists, got %d", m2.listCount)
	}

	checkList := func(name string, expected []string) {
		for i, val := range expected {
			pos := m2.FindValue(name, val)
			if pos == -1 {
				t.Errorf("value %s not found in %s", val, name)
			} else if i != pos {
				t.Errorf("expected %s at %d, got %d", val, i, pos)
			}
		}
	}

	checkList("list1", []string{"a", "b"})
	checkList("list2", []string{"x", "y"})

	var buf2 bytes.Buffer
	m2.SerializeText(&buf2)
	if buf2.String() != serialized {
		t.Errorf("text serialization mismatch after deserialization.\nOriginal:\n%s\nAfter Deserialize+Serialize:\n%s", serialized, buf2.String())
	}
}

func TestLinkedListM_BinarySerialization(t *testing.T) {
	m := NewLinkedListM()
	m.CreateList("list1")
	m.PushTail("list1", "a")
	m.PushTail("list1", "b")
	m.CreateList("list2")
	m.PushTail("list2", "x")
	m.PushTail("list2", "y")

	var buf bytes.Buffer
	m.SerializeBinary(&buf)

	m2 := NewLinkedListM()
	m2.DeserializeBinary(&buf)

	if m2.listCount != 2 {
		t.Errorf("expected 2 lists after binary deserialization, got %d", m2.listCount)
	}

	checkList := func(name string, expected []string) {
		for i, val := range expected {
			pos := m2.FindValue(name, val)
			if pos == -1 {
				t.Errorf("value %s not found in %s", val, name)
			} else if i != pos {
				t.Errorf("expected %s at %d, got %d", val, i, pos)
			}
		}
	}

	checkList("list1", []string{"a", "b"})
	checkList("list2", []string{"x", "y"})
}

func TestLinkedListM_EdgeCases(t *testing.T) {
	m := NewLinkedListM()

	m.PushHead("nonexistent", "x")
	m.PushTail("nonexistent", "x")
	m.InsertAfter("nonexistent", "a", "b")
	m.InsertBefore("nonexistent", "a", "b")
	m.DeleteHead("nonexistent")
	m.DeleteTail("nonexistent")
	m.RemoveValue("nonexistent", "x")

	m.CreateList("empty")
	m.DeleteHead("empty")
	m.DeleteTail("empty")
	m.RemoveValue("empty", "x")

	if m.listCount != 1 {
		t.Errorf("expected 1 list, got %d", m.listCount)
	}
}

func TestEscapeUnescape(t *testing.T) {
	testCases := []struct {
		original string
		escaped  string
	}{
		{"abc", "abc"},
		{"a\nb\tc\\d\r", "a\\nb\\tc\\\\d\\r"},
		{"\\", "\\\\"},
		{"\n", "\\n"},
		{"\t", "\\t"},
		{"\r", "\\r"},
	}

	for _, tc := range testCases {
		gotEscaped := iscape(tc.original)
		if gotEscaped != tc.escaped {
			t.Errorf("iscape(%q) = %q; want %q", tc.original, gotEscaped, tc.escaped)
		}

		gotUnescaped := uniscape(tc.escaped)
		if gotUnescaped != tc.original {
			t.Errorf("uniscape(%q) = %q; want %q", tc.escaped, gotUnescaped, tc.original)
		}
	}
}

func TestLinkedListM_TextSerializationWithEscape(t *testing.T) {
	m := NewLinkedListM()
	m.CreateList("list1")
	m.PushTail("list1", "a\nb")
	m.PushTail("list1", "c\td")
	m.PushTail("list1", "e\\f")
	m.CreateList("list2")
	m.PushTail("list2", "x\r\ny")
	m.PushTail("list2", "z\\t")

	var buf bytes.Buffer
	m.SerializeText(&buf)
	serialized := buf.String()

	m2 := NewLinkedListM()
	m2.DeserializeText(&buf)

	if m2.listCount != 2 {
		t.Errorf("expected 2 lists, got %d", m2.listCount)
	}

	checkList := func(name string, expected []string) {
		for i, val := range expected {
			pos := m2.FindValue(name, val)
			if pos == -1 {
				t.Errorf("value %q not found in %s", val, name)
			} else if i != pos {
				t.Errorf("expected %q at %d, got %d", val, i, pos)
			}
		}
	}

	checkList("list1", []string{"a\nb", "c\td", "e\\f"})
	checkList("list2", []string{"x\r\ny", "z\\t"})

	var buf2 bytes.Buffer
	m2.SerializeText(&buf2)
	if buf2.String() != serialized {
		t.Errorf("text serialization mismatch after deserialization.\nOriginal:\n%s\nAfter Deserialize+Serialize:\n%s", serialized, buf2.String())
	}
}
