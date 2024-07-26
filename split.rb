def expect_prefix(data, prefix)
  raise 'missing prefix' unless data.start_with?(prefix)
  data[prefix.size, data.size]
end

def decode(raw)
  raise 'expect odd' unless raw.size.odd?

  checksum = 0
  out = ''.b
  raw[0, raw.size-1].bytes.each_slice(2) do |h, l| 
    b = (h<<4)|l
    checksum = (checksum+b)&0x7f
    out << b.chr
  end

  checksum = (0x80 - checksum)&0x7f
  expected = raw[raw.size-1].ord
  raise "#{expected} != #{checksum}" unless expected == checksum

  out
end

def decode2(raw, n)
  n = 1 + 2*n
  out = decode(raw[0, n])
  raw = raw[n, raw.size]
  [raw, out]
end

def main(data)
  data = expect_prefix(data, "\xf0\x44\x03\x00\x70\x70\x02\xf7".b)
  data = expect_prefix(data, "\xf0\x44\x03\x00\x70\x74".b)

  tones = []
  64.times do
    data, tone = decode2(data, 336)
    tones << tone
  end

  ops = []
  64.times do
    data, op = decode2(data, 100)
    ops << op
  end
  expect_prefix(data, "\xf7".b)

puts '-- Tones ---'
  tones.each { |t| puts t[t.size-14,12] }
puts '-- OpMem ---'
  ops.each { |o| puts o[1,12] }
end

$stdin.binmode
main($stdin.read)
